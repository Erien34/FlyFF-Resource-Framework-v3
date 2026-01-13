#pragma once

#include <string>
#include <unordered_set>
#include <unordered_map>
#include <vector>

namespace core::manifest
{

// ------------------------------------------------------------
// High-level sections of the Player Manifest
// (used for coverage + validation)
// ------------------------------------------------------------
enum class ManifestSection
{
    Identity,
    Lifecycle,
    RuntimeState,
    PersistentState,
    Attachments,
    Context,
    Authority,
    Replication,
    HardRules
};

// ------------------------------------------------------------
// Generic field descriptor
// ------------------------------------------------------------
struct ManifestField
{
    std::string name;

    bool required   = false;
    bool persistent = false;
};

// ------------------------------------------------------------
// Lifecycle contract
// ------------------------------------------------------------
struct LifecycleContract
{
    std::vector<std::string> states;

    struct Transition
    {
        std::string from;
        std::string to;
    };

    std::vector<Transition> transitions;
};

// ------------------------------------------------------------
// PlayerManifest (canonical in-memory representation)
// ------------------------------------------------------------
struct PlayerManifest
{
    // ---------------------------
    // Meta
    // ---------------------------
    int schemaVersion = 1;
    std::string kind;     // "Player"
    std::string role;     // "runtime_upper_bound"

    // ---------------------------
    // Identity
    // ---------------------------
    std::unordered_map<std::string, ManifestField> identity;

    // ---------------------------
    // Lifecycle
    // ---------------------------
    LifecycleContract lifecycle;

    // ---------------------------
    // Runtime state (non-persistent)
    // ---------------------------
    std::unordered_map<std::string, std::vector<std::string>> runtimeState;

    // ---------------------------
    // Persistent state
    // ---------------------------
    std::unordered_map<std::string, std::vector<std::string>> persistentState;

    // ---------------------------
    // Attachments (references to other runtime objects)
    // ---------------------------
    std::unordered_set<std::string> attachments;

    // ---------------------------
    // Context bindings
    // ---------------------------
    std::unordered_map<std::string, std::vector<std::string>> context;

    // ---------------------------
    // Authority
    // ---------------------------
    std::vector<std::string> authorityLevels;
    std::unordered_set<std::string> authorityOverrides;

    // ---------------------------
    // Replication rules
    // ---------------------------
    std::unordered_map<std::string, std::vector<std::string>> replication;

    // ---------------------------
    // Hard invariants
    // ---------------------------
    std::vector<std::string> hardRules;

    // ---------------------------
    // Helpers (NO logic, NO IO)
    // ---------------------------
    bool hasIdentityField(const std::string& name) const
    {
        return identity.find(name) != identity.end();
    }
};

} // namespace core::manifest
