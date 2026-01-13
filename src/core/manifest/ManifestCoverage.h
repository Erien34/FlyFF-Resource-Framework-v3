#pragma once

#include <unordered_map>
#include <string>
#include "data/manifest/PlayerManifest.h"

namespace core::manifest
{

struct ManifestCoverageEntry
{
    size_t hits = 0;
};

struct ManifestCoverage
{
    // Section → Field → CoverageEntry
    std::unordered_map<
        ManifestSection,
        std::unordered_map<std::string, ManifestCoverageEntry>
        > sections;

    // === einzige Schreib-API ===
    void record(ManifestSection section, const std::string& field)
    {
        sections[section][field].hits++;
    }

    // === einzige Lese-API (Section total) ===
    int hitsOf(ManifestSection section) const
    {
        auto sit = sections.find(section);
        if (sit == sections.end())
            return 0;

        int sum = 0;
        for (const auto& [_, entry] : sit->second)
            sum += entry.hits;

        return sum;
    }
};

} // namespace core::manifest
