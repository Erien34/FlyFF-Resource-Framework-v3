#include "ClassifyController.h"
#include "classify/DeduplicateClassifiedFiles.h"
#include "core/classify/object/ObjectClassifier.h"
#include "global/FileIndexStore.h"
#include "global/ProjectContext.h"
#include "helper/Helper.h"
#include "log/Log.h"

using namespace data::global;
using namespace core::helper;

namespace core::classify
{
    ClassifyController::ClassifyController(ProjectContext& ctx)
        : m_ctx(ctx)
    {}

    static bool containsDomain(
        const data::discovery::SchematicClassification& sc,
        data::discovery::SchematicDomain d
        )
    {
        return std::find(sc.domains.begin(), sc.domains.end(), d) != sc.domains.end();
    }

    static bool containsTag(
        const data::discovery::SchematicClassification& sc,
        data::discovery::SchematicTag t
        )
    {
        return std::find(sc.tags.begin(), sc.tags.end(), t) != sc.tags.end();
    }

    void ClassifyController::run()
    {
        // ---------------- Phase 1 ----------------
        if (!m_ctx.classifiedPhase1)
        {
            runPhase1();
            return;
        }

        // ---------------- Phase 2 ----------------
        if (m_ctx.classifiedPhase2 &&
            m_ctx.objectFactsBuilt &&
            !m_ctx.objectClassificationCompleted)
        {
            runPhase2();
            return;
        }
    }


    ClassifyDomain ClassifyController::mapDomain(
        TechKind kind,
        const std::string& ext,
        FileOrigin origin) const
    {
        switch (kind)
        {
        case TechKind::Ignore:
        case TechKind::Unknown:
            return ClassifyDomain::None;

        case TechKind::Text:
            return (origin == FileOrigin::Source)
                       ? ClassifyDomain::Source
                       : ClassifyDomain::Text;

        case TechKind::Binary:
            return (origin == FileOrigin::Source)
                       ? ClassifyDomain::None
                       : ClassifyDomain::Binary;

        case TechKind::Image:
        case TechKind::Audio:
        case TechKind::Model:
            return ClassifyDomain::Asset;

        default:
            return ClassifyDomain::None;
        }
    }

    void ClassifyController::runPhase1()
    {
        Log::info("[Classify] Phase 1 - file classification");

        // ------------------------------------------------------------
        // 1) Build classified files (pre-dedup)
        // ------------------------------------------------------------
        m_ctx.classified.files.clear();

        for (const auto& f : m_ctx.fileIndex.files)
        {
            if (f.extension.empty())
                continue;

            const std::string ext = normalizeExtension(f.extension);

            auto it = m_ctx.discovery.extensionKinds.find(ext);
            if (it == m_ctx.discovery.extensionKinds.end())
                continue;

            TechKind kind = it->second;
            if (kind == TechKind::Unknown || kind == TechKind::Ignore)
                continue;

            ClassifyDomain domain = mapDomain(kind, ext, f.origin);
            if (domain == ClassifyDomain::None)
                continue;

            ClassifiedFile cf;
            cf.entry  = f;
            cf.kind   = kind;
            cf.domain = domain;

            m_ctx.classified.files.push_back(std::move(cf));
        }

        // ------------------------------------------------------------
        // 2) Dedup
        // ------------------------------------------------------------
        core::classify::deduplicateByContent(
            m_ctx.classified.files,
            m_ctx.hashCache
            );

        // ------------------------------------------------------------
        // 3) Active schematic domains (DEDUP VIEW)
        // ------------------------------------------------------------
        m_ctx.discovery.activeSchematicDomains.clear();

        for (const auto& cf : m_ctx.classified.files)
        {
            const std::string& path = cf.entry.absolutePath;

            auto it = m_ctx.discovery.schematicDomainsByPath.find(path);
            if (it != m_ctx.discovery.schematicDomainsByPath.end())
            {
                m_ctx.discovery.activeSchematicDomains.emplace(path, it->second);
            }
        }

        m_ctx.classifiedPhase1 = true;

        Log::info("[Classify] Phase 1 completed");
    }

    void ClassifyController::runPhase2()
    {
        Log::info("[Classify] Phase 2 - object classification");

        core::classify::object::ObjectClassifier classifier;
        core::classify::object::ObjectClassifierConfig cfg;

        m_ctx.objectClassification.clear();

        // 1️⃣ Klassifizieren
        for (const auto& [key, bound] : m_ctx.boundRuntimeObjects)
        {
            auto result =
                classifier.classify(
                    bound.candidate,
                    bound.facts,
                    cfg
                    );

            m_ctx.objectClassification[key] = std::move(result);
        }

        Log::info(
            "[Classify] Phase 2 completed: objects=" +
            std::to_string(m_ctx.objectClassification.size())
            );

        // 2️⃣ AUSWERTEN & LOGGEN (RICHTIG)
        for (const auto& [key, classification] : m_ctx.objectClassification)
        {
            if (classification.decision != data::object::ObjectDecision::Modernize)
                continue;

            Log::info("======================================");
            Log::info("[Modernize] " + key);

            for (const auto& reason : classification.reasons)
                Log::info("  Reason: " + reason);

            // Evidence aus BoundRuntimeObject holen
            auto it = m_ctx.boundRuntimeObjects.find(key);
            if (it != m_ctx.boundRuntimeObjects.end())
            {
                const auto& facts = it->second.facts;

                if (!facts.evidence.empty())
                {
                    Log::info("  Evidence:");
                    for (const auto& ev : facts.evidence)
                    {
                        Log::info(
                            "    - [" + ev.fact +
                            "] via " + ev.source +
                            " @ " + ev.function
                            );
                    }
                }
            }
        }

        for (const auto& [key, classification] : m_ctx.objectClassification)
        {
            Log::info(
                "[Decision] " + key +
                " -> " + toString(classification.decision)
                );
        }

        m_ctx.objectClassificationCompleted = true;
    }
}
