#include "ExtensionDiscovery.h"

#include "core/stats/ExtensionStats.h"
#include "core/rules/ApplyRulesToExtensions.h"
#include "helper/Helper.h"
#include "log/Log.h"

#include <filesystem>
#include <fstream>
#include <set>
#include <algorithm>
#include "json.hpp"

namespace fs = std::filesystem;
using json = nlohmann::json;
using namespace core::helper;

namespace core::discovery
{

ExtensionDiscovery::ExtensionDiscovery(
    data::global::ProjectContext& ctx)
    : m_ctx(ctx)
{
}

void ExtensionDiscovery::run()
{
    try
    {
        if (m_ctx.extensionsDiscovered)
        {
            Log::info("[ExtensionDiscovery] Already done");
            return;
        }

        const std::string path =
            m_ctx.projectRoot + "/data/internal/classify/extensions.json";

        if (!fs::exists(path))
        {
            Log::error("[ExtensionDiscovery] extensions.json missing");
            return;
        }

        // -------------------------------
        // Load JSON (SAFE)
        // -------------------------------
        json doc;
        {
            std::ifstream in(path);
            in >> doc;
        }

        if (!doc.contains("extensions") || !doc["extensions"].is_object())
        {
            Log::error("[ExtensionDiscovery] extensions missing or not object");
            return;
        }

        if (!doc.contains("ignore") || !doc["ignore"].is_array())
        {
            Log::error("[ExtensionDiscovery] ignore missing or not array");
            return;
        }

        auto& extMap = doc["extensions"];
        auto& ignore = doc["ignore"];

        // -------------------------------
        // Build ignore set
        // -------------------------------
        std::set<std::string> ignoreSet;
        for (const auto& e : ignore)
        {
            if (!e.is_string())
                continue;

            ignoreSet.insert(
                normalizeExtension(e.get<std::string>())
            );
        }

        // -------------------------------
        // Collect discovered extensions
        // -------------------------------
        std::set<std::string> discovered;

        for (const auto& file : m_ctx.fileIndex.files)
        {
            if (file.extension.empty())
                continue;

            const std::string ext =
                normalizeExtension(file.extension);

            if (ignoreSet.count(ext))
                continue;

            discovered.insert(ext);
        }

        // -------------------------------
        // Insert missing extensions
        // -------------------------------
        bool changed = false;

        for (const auto& ext : discovered)
        {
            if (!extMap.contains(ext))
            {
                extMap[ext] = {
                    {"kind", "Unknown"},
                    {"status", "auto"}
                };
                changed = true;
                Log::info("[ExtensionDiscovery] New extension discovered: " + ext);
            }
        }

        // -------------------------------
        // Save if changed
        // -------------------------------
        if (changed)
        {
            std::ofstream out(path);
            out << doc.dump(2);
            Log::info("[ExtensionDiscovery] extensions.json updated");
        }
        else
        {
            Log::info("[ExtensionDiscovery] No new extensions found");
        }

        // -------------------------------
        // Apply rules (SAFE)
        // -------------------------------
        try
        {
            core::rules::ApplyRulesToExtensions applier(m_ctx);
            applier.run();
        }
        catch (const std::exception& e)
        {
            Log::error(
                std::string("[ExtensionDiscovery] Rule exception: ") + e.what()
            );
            return;
        }

        // -------------------------------
        // Reload mapping (SAFE)
        // -------------------------------
        m_ctx.discovery.extensionKinds =
            loadExtensionKindMap(path);

        m_ctx.extensionsDiscovered = true;
    }
    catch (const std::exception& e)
    {
        Log::error(
            std::string("[ExtensionDiscovery] EXCEPTION: ") + e.what()
        );
    }
    catch (...)
    {
        Log::error("[ExtensionDiscovery] UNKNOWN EXCEPTION");
    }
}

} // namespace core::discovery
