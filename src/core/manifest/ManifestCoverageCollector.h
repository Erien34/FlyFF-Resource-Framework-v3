#pragma once

#include "core/manifest/ManifestCoverage.h"
#include "core/manifest/ManifestCoverageMapping.h"
#include "core/manifest/ManifestFieldMapping.h"
#include "core/manifest/EvidenceNormalizer.h"
#include "data/relations/PostKernelFlow.h"

namespace core::manifest
{

class ManifestCoverageCollector
{
public:
    static ManifestCoverage collect(
        const std::vector<data::relations::PostKernelFlow>& flows)
    {
        ManifestCoverage coverage;

        // =====================================================
        // 0) KERNEL TRUTH: RuntimeObject existiert → Identity
        // =====================================================
        if (!flows.empty())
        {
            // "self" = Existenz-Identity (kein Feld, sondern Tatsache)
            coverage.record(ManifestSection::Identity, "self");

            // optional aber sehr sinnvoll:
            coverage.record(ManifestSection::Lifecycle, "created");
        }

        // =====================================================
        // 1) PostKernel Evidence
        // =====================================================
        for (const auto& flow : flows)
        {
            for (const auto& node : flow.nodes)
            {
                bool hadFieldEvidence = false;

                for (const auto& ev : node.evidence)
                {
                    std::string key;

                    // semantische Evidence NICHT normalisieren
                    if (ev.find(':') != std::string::npos)
                        key = ev;
                    else
                        key = EvidenceNormalizer::norm(ev);

                    if (auto ref =
                        mapEvidenceToField(node.role, flow.objectKind, key))
                    {
                        coverage.record(ref->section, ref->field);
                        hadFieldEvidence = true;
                    }
                }

                // ---------------------------------------------
                // Role → Section Fallback (nur wenn nichts traf)
                // ---------------------------------------------
                if (!hadFieldEvidence)
                {
                    if (auto sec = mapRoleToSection(node.role))
                    {
                        coverage.record(*sec, "auto");
                    }
                }
            }
        }

        return coverage;
    }
};

} // namespace core::manifest
