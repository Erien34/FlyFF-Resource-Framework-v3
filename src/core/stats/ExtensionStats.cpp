#include "ExtensionStats.h"

#include "log/Log.h"
#include "json.hpp"

#include <unordered_map>
#include <fstream>
#include <algorithm>

using json = nlohmann::json;
using namespace data::global;

namespace
{
    std::string normalize(std::string ext)
    {
        if (!ext.empty() && ext[0] == '.')
            ext.erase(0, 1);

        std::transform(ext.begin(), ext.end(), ext.begin(),
                       [](unsigned char c){ return std::tolower(c); });

        return ext;
    }
}

namespace core::stats
{
void ExtensionStats::logDiscoveryStats(const ProjectContext& ctx)
{
    // ---------------------------
    // 1) Dateien pro Extension
    // ---------------------------
    std::unordered_map<std::string, size_t> filesByExt;

    for (const auto& f : ctx.fileIndex.files)
    {
        filesByExt[normalize(f.extension)]++;
    }

    // ---------------------------
    // 2) extensions.json laden
    // ---------------------------
    const std::string extPath =
        ctx.projectRoot + "/data/internal/classify/extensions.json";

    json extDoc;
    {
        std::ifstream in(extPath);
        if (!in.is_open())
        {
            core::Log::error("[Stats] Failed to open extensions.json");
            return;
        }
        in >> extDoc;
    }

    // ---------------------------
    // 3) Stats vorbereiten
    // ---------------------------
    std::unordered_map<std::string, size_t> filesByKind;
    std::unordered_map<std::string, size_t> unknownByExt;

    for (auto& [ext, count] : filesByExt)
    {
        const auto& info = extDoc["extensions"].value(ext, json::object());
        const std::string kind = info.value("kind", "Unknown");

        filesByKind[kind] += count;

        if (kind == "Unknown")
            unknownByExt[ext] = count;
    }

    // ---------------------------
    // 4) Logging
    // ---------------------------
    core::Log::info("[Stats] Files by TechKind:");
    for (const auto& [kind, count] : filesByKind)
        core::Log::info("  " + kind + " -> " + std::to_string(count));

    if (!unknownByExt.empty())
    {
        core::Log::info("[Stats] Unknown extensions (by file count):");
        for (const auto& [ext, count] : unknownByExt)
            core::Log::info("  ." + ext + " -> " + std::to_string(count));
    }
}
}
