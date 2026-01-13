#include "classify/object/ObjectClassifier.h"
#include "data/object/ObjectFacts.h"
#include "data/object/ObjectCandidate.h"
#include "data/object/ObjectClassification.h"

namespace core::classify::object
{

using namespace data::object;

ObjectClassification ObjectClassifier::classify(
    const ObjectCandidate& c,
    const ObjectFacts& f,
    const ObjectClassifierConfig& cfg)
{
    ObjectClassification out;
    out.objectName = c.name;

    bool fatal = false;
    bool needsModernize = false;

    // -------------------------------------------------
    // 1️⃣ Ghost Object (FATAL)
    // -------------------------------------------------
    if (!f.hasIdentity &&
        !f.hasLifecycle &&
        !f.hasRuntimeState)
    {
        fatal = true;
        out.reasons.push_back(
            "Ghost object (no identity, lifecycle, or runtime state)");
    }

    // -------------------------------------------------
    // 2️⃣ Ephemeral Object
    // -------------------------------------------------
    if (f.lifecycleHits < cfg.minLifecycleHitsForRuntime)
    {
        out.decision = ObjectDecision::Ignore;
        out.reasons.push_back("Ephemeral lifecycle (helper / transient)");
        return out;
    }

    // -------------------------------------------------
    // 3️⃣ Replication Violations
    // -------------------------------------------------
    if (cfg.requireIdentityForReplication &&
        f.hasReplication &&
        !f.hasIdentity)
    {
        needsModernize = true;
        out.reasons.push_back(
            "Replication without identity");
    }

    // -------------------------------------------------
    // 4️⃣ Authority Conflicts
    // -------------------------------------------------
    if (f.hasReplication &&
        f.systemOnlyAuthority &&
        !cfg.allowSystemOnlyReplication)
    {
        needsModernize = true;
        out.reasons.push_back(
            "Authority conflicts with replication");
    }

    // -------------------------------------------------
    // 5️⃣ Final Decision (EXACTLY ONCE)
    // -------------------------------------------------
    if (fatal)
    {
        out.decision = ObjectDecision::Kill;
    }
    else if (needsModernize)
    {
        out.decision = ObjectDecision::Modernize;
    }
    else
    {
        out.decision = ObjectDecision::Keep;
        out.reasons.push_back("Meets runtime requirements");
    }

    return out;
}

}
