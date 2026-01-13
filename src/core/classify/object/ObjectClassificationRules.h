#pragma once

namespace core::classify::object
{

struct ObjectClassifierConfig
{
    // harte Mindestanforderungen
    bool requireIdentityForReplication = true;
    bool requireLifecycleForRuntime    = true;

    bool allowSystemOnlyReplication = true;

    // Ephemeral-Grenzen
    int minLifecycleHitsForRuntime = 5;

    // Policy-Schalter (Simulation!)
    bool allowEphemeralObjects = true;
};

}
