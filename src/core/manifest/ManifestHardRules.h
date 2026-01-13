#pragma once

#include <vector>
#include <string>

#include "manifest/ManifestSummery.h"

namespace core::manifest
{

enum class HardRuleSeverity
{
    Info,
    Warning,
    Error
};

struct HardRuleViolation
{
    std::string ruleId;
    HardRuleSeverity severity;
    std::string message;
};

std::vector<HardRuleViolation>
evaluateHardRules(const ManifestSummary& summary);

}
