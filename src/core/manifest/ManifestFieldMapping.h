#pragma once

#include "data/manifest/PlayerManifest.h"
#include "data/relations/PostKernelFlow.h"
#include <optional>
#include <string>

namespace core::manifest
{

struct ManifestFieldRef
{
    ManifestSection section;
    std::string field;
};

// rein deklarativ!
std::optional<ManifestFieldRef>
mapEvidenceToField(
    data::relations::PostKernelRole role,
    data::relations::RuntimeObjectKind kind,
    const std::string& norm);

} // namespace core::manifest
