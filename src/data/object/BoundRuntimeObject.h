#pragma once

#include <string>
#include <vector>

#include "data/object/ObjectCandidate.h"
#include "data/object/ObjectFacts.h"
#include "data/object/ObjectClassification.h"

#include "data/relations/RuntimeFlow.h"
#include "data/relations/PostKernelFlow.h"

#include "core/manifest/ManifestCoverage.h"
#include "core/manifest/ManifestHardRules.h"

namespace data::object
{

struct BoundRuntimeObject
{
    // =====================================================
    // Identity
    // =====================================================
    std::string name;   // Objektname (z. B. Player, Guild, QuestState)
    data::relations::RuntimeObjectKind kind;

    // =====================================================
    // Discovery
    // =====================================================
    ObjectCandidate candidate;

    // =====================================================
    // Analyze (Runtime)
    // =====================================================
    std::vector<data::relations::RuntimeCreationFlow> runtimeFlows;
    std::vector<data::relations::PostKernelFlow>      postKernelFlows;

    // =====================================================
    // Manifest / Semantik
    // =====================================================
    core::manifest::ManifestCoverage coverage;
    std::vector<core::manifest::HardRuleViolation> violations;

    std::vector<std::string> kernelEvidence;

    // =====================================================
    // Derived
    // =====================================================
    ObjectFacts facts;
    ObjectClassification classification;
};

} // namespace data::object
