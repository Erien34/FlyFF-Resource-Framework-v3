#pragma once

#include "data/manifest/ManifestDocument.h"
#include "data/manifest/PlayerManifest.h"

namespace core::manifest
{

struct ManifestBuilder
{
    static PlayerManifest build(
        const data::manifest::ManifestDocument& doc
        );
};

} // namespace core::manifest
