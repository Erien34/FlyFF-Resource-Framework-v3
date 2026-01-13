#include "AnalyzeController.h"
#include "log/Log.h"
#include "core/source/Analyze.h"

#include "core/analyze/relations/RuntimeBacktraceBuilder.h"
#include "core/analyze/relations/RuntimeCreationClassifier.h"
#include "core/analyze/relations/CallGraphBuilder.h"
#include "core/analyze/relations/FlowFrequencyAnalyzer.h"
#include "core/analyze/relations/FlowReducer.h"
#include "core/analyze/relations/KernelInputExtractor.h"
#include "core/analyze/relations/PostKernelFlowBuilder.h"
#include "data/relations/PostKernelFlow.h"

#include "core/manifest/ManifestLoader.h"
#include "core/manifest/ManifestBuilder.h"
#include "core/manifest/ManifestCoverageCollector.h"
#include "core/manifest/ManifestSummery.h"
#include "core/manifest/ManifestHardRules.h"


#include "core/analyze/ObjectFactsBuilder.h"
#include "core/analyze/ObjectBinder.h"
#include "core/analyze/FunctionIndexBuilder.h"

#include <algorithm>
#include <string>

namespace core::analyze
{
static const char* kindName(data::relations::RuntimeObjectKind k)
{
    using K = data::relations::RuntimeObjectKind;
    switch (k)
    {
    case K::Item: return "Item";
    case K::World: return "World";
    case K::Monster: return "Monster";
    case K::UI: return "UI";
    case K::Skill: return "Skill";
    case K::Effect: return "Effect";
    case K::Player: return "Player";
    case K::Account: return "Account";
    case K::Inventory: return "Inventory";
    case K::Party: return "Party";
    case K::Guild: return "Guild";
    case K::Mail: return "Mail";
    case K::QuestState: return "QuestState";
    case K::Pet: return "Pet";
        break;
    }
    return "Unknown";
}

AnalyzeController::AnalyzeController(data::global::ProjectContext& ctx)
    : m_ctx(ctx)
{
}

void AnalyzeController::run()
{
    Log::info("[AnalyzeKernel] Starting runtime kernel analysis");
    Log::info("[AnalyzeKernel] Preparing function map");

    core::source::Analyze sourceAnalyze(m_ctx);

    if (!m_ctx.manifestLoaded)
    {
        auto doc =
            core::manifest::ManifestLoader::loadFromFile(
                m_ctx.playerManifestPath);

        m_playerManifest =
            core::manifest::ManifestBuilder::build(doc);

        m_ctx.manifestLoaded = true;
    }

    // ------------------------------------------------------------
    // Analyze source files → FunctionMap
    // ------------------------------------------------------------
    for (auto& lf : m_ctx.loaded.files)
    {
        if (lf.source.kind == data::global::TechKind::Text)
            sourceAnalyze.analyze(lf);
    }

    m_ctx.functionMapBuilt = true;

    // ------------------------------------------------------------
    // Build FunctionIndex (canonical)
    // ------------------------------------------------------------
    core::analyze::FunctionIndexBuilder indexBuilder(m_ctx);
    indexBuilder.run();
    m_ctx.functionIndexBuilt = true;

    // ------------------------------------------------------------
    // Build CallGraph ONCE
    // ------------------------------------------------------------
    core::analyze::relations::CallGraphBuilder cgBuilder(m_ctx.functionIndex);
    auto callGraph = cgBuilder.build();

    using data::relations::RuntimeObjectKind;
    const RuntimeObjectKind kinds[] =
        {
            RuntimeObjectKind::Player,
            RuntimeObjectKind::Account,
            RuntimeObjectKind::Inventory,
            RuntimeObjectKind::Party,
            RuntimeObjectKind::Guild,
            RuntimeObjectKind::Mail,
            RuntimeObjectKind::QuestState,
            RuntimeObjectKind::Pet
        };

    // ============================================================
    // PER RUNTIME OBJECT KIND
    // ============================================================
    for (auto kind : kinds)
    {
        // --------------------------------------------------------
        // Runtime Backtrace (SINK + CallGraph)
        // --------------------------------------------------------
        core::analyze::relations::RuntimeBacktraceBuilder backtrace(
            m_ctx.functionIndex,
            callGraph
            );

        core::analyze::relations::RuntimeBacktraceConfig btcfg;
        btcfg.maxDepth = 10;

        auto traced = backtrace.buildRuntimeFlows(kind, btcfg);

        Log::info(
            "[Dbg] kind=" +
            std::string(kindName(kind)) +
            " traced=" +
            std::to_string(traced.size())
            );

        if (traced.empty())
            continue;

        // --------------------------------------------------------
        // Flow analysis
        // --------------------------------------------------------
        auto freq =
            core::analyze::relations::FlowFrequencyAnalyzer::analyzeRuntimeFlows(traced);

        auto top =
            core::analyze::relations::FlowFrequencyAnalyzer::topN(freq, 30);

        auto reduced =
            core::analyze::relations::FlowReducer::reduce(traced);

        auto groups =
            core::analyze::relations::RuntimeCreationClassifier::classify(reduced);

        // --------------------------------------------------------
        // Kernel Input Extraction
        // --------------------------------------------------------
        core::analyze::relations::KernelInputExtractorConfig kcfg;
        kcfg.requiredCoverage          = 0.999;
        kcfg.stopAtInitialize          = true;
        kcfg.includeInitializeEvidence = true;
        kcfg.ignoreIntegrate           = true;
        kcfg.useSignatureParameters    = true;

        auto report =
            core::analyze::relations::KernelInputExtractor::discoverKernelInputs(
                kind,
                reduced,
                m_ctx.functionIndex,
                kcfg
                );

        std::vector<std::string> kernelEvidence;
        kernelEvidence.reserve(report.allFields.size());
        for (const auto& f : report.allFields)
            kernelEvidence.push_back(f);

        // --------------------------------------------------------
        // Post-Kernel Forward Flow
        // --------------------------------------------------------
        core::analyze::relations::PostKernelFlowConfig pcfg;
        pcfg.maxDepth = 10;
        pcfg.maxNodes = 1500;
        pcfg.useRelevanceFilter = false;
        pcfg.stopAtLoaderBoundary = false;
        pcfg.seedEvidence = kernelEvidence;

        for (const auto& lc : report.lifecycle)
            pcfg.seedEvidence.push_back(lc);

        for (const auto& f : report.required)
            pcfg.seedFields.push_back(f);
        for (const auto& f : report.optional)
            pcfg.seedFields.push_back(f);

        // --------------------------------------------------------
        // Start functions = highest callers per runtime flow
        // --------------------------------------------------------
        std::vector<std::string> startFns;
        startFns.reserve(traced.size());

        for (const auto& flow : traced)
        {
            if (!flow.chain.empty())
                startFns.push_back(flow.chain.back().function);
        }

        Log::info(
            "[PostKernel] kind=" +
            std::string(kindName(kind)) +
            " startFns=" + std::to_string(startFns.size()) +
            " traced="   + std::to_string(traced.size())
            );

        // --------------------------------------------------------
        // PostKernelFlowBuilder
        // --------------------------------------------------------
        core::analyze::relations::PostKernelFlowBuilder post(m_ctx.functionIndex, callGraph);
        auto postFlows = post.build(kind, startFns, pcfg);

        // --------------------------------------------------------
        // Manifest Coverage
        // --------------------------------------------------------
        auto coverage =
            core::manifest::ManifestCoverageCollector::collect(postFlows);

        Log::info(
            "[ManifestCoverage] kind=" +
            std::string(kindName(kind)) +
            " ID=" + std::to_string(coverage.hitsOf(core::manifest::ManifestSection::Identity)) +
            " LC=" + std::to_string(coverage.hitsOf(core::manifest::ManifestSection::Lifecycle)) +
            " S="  + std::to_string(coverage.hitsOf(core::manifest::ManifestSection::RuntimeState)) +
            " R="  + std::to_string(coverage.hitsOf(core::manifest::ManifestSection::Replication))
            );

        auto summary    = core::manifest::buildManifestSummary(coverage);
        auto violations = core::manifest::evaluateHardRules(summary);

        if (!violations.empty())
        {
            Log::warn(
                "[HardRules] " +
                std::string(kindName(kind)) +
                " violations=" +
                std::to_string(violations.size())
                );

            for (const auto& v : violations)
                Log::warn(" - " + v.ruleId + ": " + v.message);
        }

        // --------------------------------------------------------
        // Object facts
        // --------------------------------------------------------
        data::object::ObjectCandidate candidate;
        candidate.name = kindName(kind);

        auto facts =
            core::analyze::ObjectFactsBuilder::build(
                candidate,
                coverage,
                violations
                );

        m_ctx.objectFacts.facts[candidate.name] = std::move(facts);

        data::analyze::RuntimeAnalyzeResult result;
        result.kind = kind;
        result.runtimeFlows    = traced;
        result.postKernelFlows = postFlows;
        result.coverage        = coverage;
        result.violations      = violations;
        result.kernelEvidence  = kernelEvidence;

        m_ctx.analyze.runtime[kind] = std::move(result);

    }
    Log::info("[AnalyzeKernel] Runtime kernel analysis finished");
    m_ctx.analyzed = true;
}

} // namespace core::analyze
