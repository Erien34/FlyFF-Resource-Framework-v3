#pragma once

#include <string>
#include <unordered_set>
#include <json.hpp>

namespace data::manifest
{

struct ManifestDocument
{
    std::string kind;
    int schemaVersion = 0;

    // top-level sections (identity, lifecycle, runtimeState, ...)
    std::unordered_set<std::string> sections;

    // full raw json (read-only usage!)
    nlohmann::json raw;
};

} // namespace data::manifest
