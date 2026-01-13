#pragma once

#include <unordered_map>
#include "data/manifest/PlayerManifest.h"
#include "manifest/ManifestCoverage.h"

namespace core::manifest
{

struct ManifestSectionStats
{
    int count = 0;
};

struct ManifestSummary
{
    std::unordered_map<ManifestSection, ManifestSectionStats> sections;

    int get(ManifestSection sec) const;
};

ManifestSummary buildManifestSummary(
    const ManifestCoverage& coverage);

}
