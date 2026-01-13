#pragma once

#include <unordered_map>
#include "data/relations/RuntimeFlow.h"
#include "data/relations/PostKernelFlow.h"
#include "core/manifest/ManifestCoverage.h"
#include "core/manifest/ManifestHardRules.h"

namespace data::analyze
{

struct RuntimeAnalyzeResult
{
    data::relations::RuntimeObjectKind kind;

    std::vector<data::relations::RuntimeCreationFlow> runtimeFlows;
    std::vector<data::relations::PostKernelFlow>      postKernelFlows;

    core::manifest::ManifestCoverage coverage;
    std::vector<core::manifest::HardRuleViolation> violations;

    std::vector<std::string> kernelEvidence;
};

struct AnalyzeStore
{
    std::unordered_map<
        data::relations::RuntimeObjectKind,
        RuntimeAnalyzeResult
    > runtime;

    bool completed = false;
};

}
