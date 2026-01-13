#pragma once

#include <string>
#include <unordered_map>
#include "data/global/FileIndexStore.h"
#include "json.hpp"

namespace core::helper
{
    // TechKind <-> string
    std::string techKindToString(data::global::TechKind kind);
    data::global::TechKind techKindFromString(const std::string& str);

    // Normalisierung
    std::string normalizeExtension(std::string ext);
    data::global::TechKind parseTechKind(const std::string& kind);

    std::unordered_map<std::string, data::global::TechKind>
    loadExtensionKindMap(const std::string& extensionsJsonPath);
    bool writeJsonAtomic(const std::string& path, const nlohmann::json& j);
}
