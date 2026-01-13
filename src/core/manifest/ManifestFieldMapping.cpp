#include "core/manifest/ManifestFieldMapping.h"

namespace core::manifest
{

static bool isSelfIdentity(
    data::relations::RuntimeObjectKind kind,
    const std::string& norm)
{
    using K = data::relations::RuntimeObjectKind;

    switch (kind)
    {
    case K::Player:     return norm == "playerid";
    case K::Account:    return norm == "accountid";
    case K::Guild:      return norm == "guildid";
    case K::Mail:       return norm == "messageid";
    case K::Inventory:  return norm == "persistentid";
    case K::Pet:        return norm == "petid";
    case K::QuestState: return norm == "stateid" || norm == "questid";
    default:            return false;
    }
}

std::optional<ManifestFieldRef>
mapEvidenceToField(
    data::relations::PostKernelRole role,
    data::relations::RuntimeObjectKind kind,
    const std::string& norm)
{
    using MS  = ManifestSection;
    using PKR = data::relations::PostKernelRole;

    // =====================================================
    // 1) Identity (NUR Selbst-Identität!)
    // =====================================================
    if (isSelfIdentity(kind, norm))
    {
        return {{ MS::Identity, norm }};
    }

    // =====================================================
    // 2) Context (Welt / Umgebung / Spawn)
    // =====================================================
    if (norm == "worldcontext"   ||
        norm == "mapcontext"     ||
        norm == "channelcontext" ||
        norm == "spawncontext")
    {
        return {{ MS::Context, norm }};
    }

    // =====================================================
    // 3) Persistent State (IDs, gespeicherter Zustand)
    // =====================================================
    if (norm == "persistentid")
    {
        return {{ MS::PersistentState, "persistentId" }};
    }

    // =====================================================
    // 4) Runtime State (nur Update / Use)
    // =====================================================
    if (role == PKR::Update || role == PKR::Use)
    {
        // Health / Energy
        if (norm == "hp" || norm == "mp" ||
            norm == "health" || norm == "mana" ||
            norm == "energy" || norm == "stamina")
        {
            return {{ MS::RuntimeState, norm }};
        }

        // Position / Transform
        if (norm == "x" || norm == "y" || norm == "z" ||
            norm == "pos" || norm == "position" ||
            norm == "rotation" || norm == "dir")
        {
            return {{ MS::RuntimeState, "transform" }};
        }

        // Status / Flags
        if (norm == "status" || norm == "state" ||
            norm == "buff" || norm == "debuff" ||
            norm == "flag" || norm == "alive" ||
            norm == "dead" || norm == "combat")
        {
            return {{ MS::RuntimeState, norm }};
        }

        // Counters / Progress
        if (norm == "count" || norm == "counter" ||
            norm == "progress" || norm == "step" ||
            norm == "stage" || norm == "value")
        {
            return {{ MS::RuntimeState, norm }};
        }
    }

    // =====================================================
    // 5) Attachments (Referenzen auf andere Objekte)
    // =====================================================
    if (norm == "accountid")   return {{ MS::Attachments, "accountRef" }};
    if (norm == "ownerid")     return {{ MS::Attachments, "ownerRef" }};
    if (norm == "guildid")     return {{ MS::Attachments, "guildRef" }};
    if (norm == "groupid")     return {{ MS::Attachments, "groupRef" }};
    if (norm == "memberid")    return {{ MS::Attachments, "memberRef" }};
    if (norm == "petid")       return {{ MS::Attachments, "petRef" }};
    if (norm == "senderid")    return {{ MS::Attachments, "senderRef" }};
    if (norm == "receiverid")  return {{ MS::Attachments, "receiverRef" }};

    // Role-basierte Präzisierung
    if (role == PKR::Attach || role == PKR::Resolve)
    {
        if (norm == "guildid") return {{ MS::Attachments, "guildRef" }};
        if (norm == "petid")   return {{ MS::Attachments, "petRef" }};
    }

    // =====================================================
    // 6) Authority
    // =====================================================
    if (norm == "isserver" ||
        norm == "server" ||
        norm == "worldserver" ||
        norm == "loginserver")
    {
        return {{ MS::Authority, "serverOnly" }};
    }

    if (role == PKR::Registry || role == PKR::Create)
    {
        return {{ MS::Authority, "systemOnly" }};
    }

    if (norm == "isgm" ||
        norm == "admin" ||
        norm == "gmlevel" ||
        norm == "checkgm")
    {
        return {{ MS::Authority, "gmOnly" }};
    }

    if (norm == "ownerid" ||
        norm == "isowner" ||
        norm == "checkowner")
    {
        return {{ MS::Authority, "ownerOnly" }};
    }

    // =====================================================
    // 7) Replication
    // =====================================================
    if (role == PKR::Update &&
        (norm == "flag" || norm == "state" || norm == "value"))
    {
        return {{ MS::Replication, "delta" }};
    }

    if (role == PKR::Attach)
    {
        return {{ MS::Replication, "snapshot" }};
    }

    if (norm == "replicate" ||
        norm == "sync" ||
        norm == "broadcast")
    {
        return {{ MS::Replication, "replicated" }};
    }

    // =====================================================
    // 8) Kein Treffer
    // =====================================================
    return std::nullopt;
}

} // namespace core::manifest
