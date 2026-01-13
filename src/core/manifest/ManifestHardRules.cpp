#include "core/manifest/ManifestHardRules.h"

namespace core::manifest
{

static inline bool has(const ManifestSummary& s, ManifestSection sec)
{
    return s.get(sec) > 0;
}

std::vector<HardRuleViolation>
evaluateHardRules(const ManifestSummary& s)
{
    std::vector<HardRuleViolation> out;

    const bool hasIdentity     = has(s, ManifestSection::Identity);
    const bool hasLifecycle    = has(s, ManifestSection::Lifecycle);
    const bool hasRuntimeState = has(s, ManifestSection::RuntimeState);
    const bool hasAuthority    = has(s, ManifestSection::Authority);
    const bool hasReplication  = has(s, ManifestSection::Replication);
    const bool hasPersistent   = has(s, ManifestSection::PersistentState);
    const bool hasAttachments  = has(s, ManifestSection::Attachments);

    if (hasReplication && !hasIdentity)
        out.push_back({"HR-IDENTITY-001", HardRuleSeverity::Error,
                       "Replication requires Identity"});

    if (hasPersistent && !hasIdentity)
        out.push_back({"HR-IDENTITY-002", HardRuleSeverity::Error,
                       "PersistentState requires Identity"});

    if (hasRuntimeState && !hasLifecycle)
        out.push_back({"HR-LIFECYCLE-001", HardRuleSeverity::Error,
                       "RuntimeState without Lifecycle"});

    if (hasAuthority && hasReplication)
        out.push_back({"HR-AUTH-001", HardRuleSeverity::Error,
                       "systemOnly authority conflicts with replication"});

    if (hasAuthority && !hasRuntimeState)
        out.push_back({"HR-AUTH-002", HardRuleSeverity::Warning,
                       "Authority without RuntimeState"});

    if (hasReplication && !hasAuthority)
        out.push_back({"HR-REPL-001", HardRuleSeverity::Warning,
                       "Replication without explicit Authority"});

    if (hasReplication && !hasLifecycle)
        out.push_back({"HR-REPL-002", HardRuleSeverity::Error,
                       "Replication without Lifecycle"});

    if (hasPersistent && !hasLifecycle)
        out.push_back({"HR-PERSIST-001", HardRuleSeverity::Error,
                       "PersistentState without Load lifecycle"});

    if (hasAttachments && !hasIdentity && !hasAuthority)
        out.push_back({"HR-TOPO-001", HardRuleSeverity::Warning,
                       "Attachments without Identity or Authority"});

    if (!hasIdentity && !hasAuthority && !hasLifecycle)
        out.push_back({"HR-SAFE-001", HardRuleSeverity::Error,
                       "Ghost Runtime Object"});

    return out;
}

}
