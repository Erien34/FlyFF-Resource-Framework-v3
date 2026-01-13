#include "ManifestLoader.h"
#include "log/Log.h"

#include <fstream>

using namespace core::manifest;
using namespace data::manifest;

ManifestDocument ManifestLoader::loadFromFile(
    const std::string& path
)
{
    ManifestDocument doc;

    std::ifstream in(path);
    if (!in)
    {
        core::Log::error("[ManifestLoader] Cannot open manifest: " + path);
        return doc;
    }

    try
    {
        in >> doc.raw;
    }
    catch (const std::exception& e)
    {
        core::Log::error(
            std::string("[ManifestLoader] JSON parse error: ") + e.what()
        );
        return doc;
    }

    // ---- minimal required fields ----
    if (doc.raw.contains("kind"))
        doc.kind = doc.raw["kind"].get<std::string>();

    if (doc.raw.contains("schemaVersion"))
        doc.schemaVersion = doc.raw["schemaVersion"].get<int>();

    // ---- collect top-level sections ----
    for (auto it = doc.raw.begin(); it != doc.raw.end(); ++it)
    {
        const std::string& key = it.key();

        // meta keys we ignore for coverage
        if (key == "schemaVersion" ||
            key == "kind" ||
            key == "status" ||
            key == "role")
            continue;

        doc.sections.insert(key);
    }

    core::Log::info(
        "[ManifestLoader] Loaded manifest kind=" + doc.kind +
        " sections=" + std::to_string(doc.sections.size())
    );

    return doc;
}
