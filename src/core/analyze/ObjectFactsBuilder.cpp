#include "ObjectFactsBuilder.h"

using namespace data::object;
using namespace core::manifest;

namespace core::analyze
{

ObjectFacts ObjectFactsBuilder::build(
    const ObjectCandidate& c,
    const ManifestCoverage& cov,
    const std::vector<HardRuleViolation>& violations)
{
    ObjectFacts f;
    f.name = c.name;

    // ---------- Manifest derived ----------
    f.hasIdentity      = cov.hitsOf(ManifestSection::Identity) > 0;

    f.lifecycleHits = cov.hitsOf(ManifestSection::Lifecycle) >0;
    f.hasRuntimeState  = cov.hitsOf(ManifestSection::RuntimeState) > 0;
    f.hasPersistence   = cov.hitsOf(ManifestSection::PersistentState) > 0;
    f.hasAttachments   = cov.hitsOf(ManifestSection::Attachments) > 0;
    f.hasAuthority     = cov.hitsOf(ManifestSection::Authority) > 0;
    f.hasReplication   = cov.hitsOf(ManifestSection::Replication) > 0;
    f.lifecycleHits    = cov.hitsOf(ManifestSection::Lifecycle) > 0;

    // ---------- Hard rules ----------
    if (!violations.empty())
    {
        f.violatesHardRules = true;
        for (const auto& v : violations)
            f.hardRuleIds.push_back(v.ruleId);
    }

    return f;
}

} // namespace core::analyze
