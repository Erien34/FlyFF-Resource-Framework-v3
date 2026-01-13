#pragma once

#include <string>
#include <vector>

namespace data::object
{
struct ObjectFactEvidence
{
    std::string fact;        // "Identity", "Replication", ...
    std::string source;      // "PostKernelFlow", "RuntimeCreationFlow"
    std::string function;    // canonical function name
};

enum class LifetimeKind
{
    Unknown,
    Frame,
    Session,
    World,
    Persistent
};

enum class ObjectRole
{
    Unknown,
    RuntimeEntity,
    RuntimeStateHolder,
    ZoneRuleCarrier,
    DataCarrier,
    EphemeralHelper,
    LegacyGodObject
};

struct ObjectFacts
{
    std::string name;

    // ---------- Core existence ----------
    bool hasIdentity        = false;
    bool hasLifecycle       = false;
    bool hasRuntimeState    = false;
    bool hasPersistence     = false;

    // ---------- Topology ----------
    bool hasAttachments     = false;

    // ---------- Distributed systems ----------
    bool hasAuthority       = false;
    bool systemOnlyAuthority = false;
    bool hasReplication     = false;


    // ---------- Kernel observations ----------
    int createCount         = 0;
    int destroyCount        = 0;
    int runtimeStateWrites  = 0;
    int lifecycleHits = 0;
    int runtimeStateHits = 0;

    // ---------- Hard rules ----------
    bool violatesHardRules  = false;
    std::vector<std::string> hardRuleIds;
    std::vector<ObjectFactEvidence> evidence;

    ObjectRole   inferredRole   = ObjectRole::Unknown;
    LifetimeKind inferredLife   = LifetimeKind::Unknown;

};



} // namespace data::object
