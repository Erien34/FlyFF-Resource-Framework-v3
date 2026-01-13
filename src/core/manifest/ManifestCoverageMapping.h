#pragma once

#include "data/relations/PostKernelFlow.h"
#include "data/manifest/PlayerManifest.h"
#include <optional>

namespace core::manifest
{

inline std::optional<ManifestSection>
mapRoleToSection(data::relations::PostKernelRole role)
{
    using R = data::relations::PostKernelRole;

    switch (role)
    {
    case R::Create:
    case R::Load:
    case R::Spawn:
    case R::Destroy:
        return ManifestSection::Lifecycle;

    case R::Attach:
        return ManifestSection::Attachments;

    case R::Update:
    case R::Use:
        return ManifestSection::RuntimeState;

    case R::Registry:
        return ManifestSection::Context;

    case R::Resolve:
        return ManifestSection::PersistentState;

    default:
        return std::nullopt;
    }
}


inline const char* sectionName(ManifestSection s)
{
    switch (s)
    {
    case ManifestSection::Identity:        return "Identity";
    case ManifestSection::Lifecycle:       return "Lifecycle";
    case ManifestSection::RuntimeState:    return "RuntimeState";
    case ManifestSection::PersistentState: return "PersistentState";
    case ManifestSection::Attachments:     return "Attachments";
    case ManifestSection::Context:         return "Context";
    case ManifestSection::Authority:       return "Authority";
    case ManifestSection::Replication:     return "Replication";
    case ManifestSection::HardRules:       return "HardRules";
    }
    return "Unknown";
}

} // namespace core::manifest
