#pragma once

#include "data/object/ObjectFacts.h"
#include "data/object/ObjectCandidate.h"
#include "core/manifest/ManifestCoverage.h"
#include "core/manifest/ManifestHardRules.h"

namespace core::analyze
{

class ObjectFactsBuilder
{
public:
    static data::object::ObjectFacts build(
        const data::object::ObjectCandidate& candidate,
        const core::manifest::ManifestCoverage& coverage,
        const std::vector<core::manifest::HardRuleViolation>& violations);
};

} // namespace core::analyze
