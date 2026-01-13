#include "ObjectBinder.h"

#include "core/analyze/ObjectFactsBuilder.h"
#include "core/classify/object/ObjectClassifier.h"
#include "log/Log.h"

#include <string>

using namespace data::relations;
using namespace data::object;

namespace core::analyze
{

static const char* kindName(RuntimeObjectKind k)
{
    using K = RuntimeObjectKind;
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
    default: return "Unknown";
    }
}

static bool candidateMatchesRuntime(
    const ObjectCandidate& c,
    const data::analyze::RuntimeAnalyzeResult& r)
{
    const std::string& name = c.name; // e.g. "player", "account", ...

    if (name.empty())
        return false;

    // 1) RuntimeCreationFlows (stärkeres Signal)
    for (const auto& flow : r.runtimeFlows)
    {
        if (flow.sinkFunction.find(name) != std::string::npos)
            return true;

        for (const auto& node : flow.chain)
        {
            if (node.function.find(name) != std::string::npos)
                return true;
        }
    }

    // 2) PostKernelFlows
    for (const auto& flow : r.postKernelFlows)
    {
        if (flow.startFunction.find(name) != std::string::npos)
            return true;

        for (const auto& node : flow.nodes)
        {
            if (node.function.find(name) != std::string::npos)
                return true;
        }
    }

    return false;
}

void ObjectBinder::bind(data::global::ProjectContext& ctx)
{
    Log::info("[ObjectBinder] Binding runtime objects");

    ctx.boundRuntimeObjects.clear();

    core::classify::object::ObjectClassifier classifier;
    core::classify::object::ObjectClassifierConfig cfg;

    // AnalyzeController → ctx.analyze.runtime
    for (const auto& [kind, analyze] : ctx.analyze.runtime)
    {
        for (const auto& [_, candidate] : ctx.discovery.objectReport.objects)
        {
            if (!candidateMatchesRuntime(candidate, analyze))
                continue;

            data::object::BoundRuntimeObject obj;
            obj.name      = candidate.name;
            obj.kind      = kind;
            obj.candidate = candidate;

            // -------- Runtime data --------
            obj.runtimeFlows    = analyze.runtimeFlows;
            obj.postKernelFlows = analyze.postKernelFlows;
            obj.coverage        = analyze.coverage;
            obj.violations      = analyze.violations;
            obj.kernelEvidence  = analyze.kernelEvidence;

            // -------- Facts --------
            obj.facts =
                core::analyze::ObjectFactsBuilder::build(
                    candidate,
                    analyze.coverage,
                    analyze.violations);

            // -------- Classification --------
            obj.classification =
                classifier.classify(candidate, obj.facts, cfg);

            // -------- Stable key --------
            const std::string key =
                std::string(kindName(kind)) + ":" + obj.name;

            ctx.boundRuntimeObjects[key] = std::move(obj);
        }
    }

    Log::info(
        "[ObjectBinder] Bound objects=" +
        std::to_string(ctx.boundRuntimeObjects.size()));
}

} // namespace core::analyze
