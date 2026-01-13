#include "core/rules/ApplyRulesToExtensions.h"
#include "core/rules/RuleLoader.h"
#include "helper/Helper.h"
#include "json.hpp"
#include "log/Log.h"

#include <fstream>

using json = nlohmann::json;
using namespace core::helper;

namespace core::rules
{

static const char* EXTENSIONS_JSON_SKELETON = R"json(
{
  "default": "Unknown",
  "extensions": {},
  "ignore": [],
  "meta": {
    "description": "Technical file type classification (format-level only)",
    "version": 1
  }
}
)json";

void ApplyRulesToExtensions::run()
{
    try
    {
        const std::string extensionsPath =
            m_ctx.projectRoot + "/data/internal/classify/extensions.json";
        const std::string rulesPath =
            m_ctx.projectRoot + "/data/internal/classify/rules.json";

        // 1) Load or create extensions.json (SAFE)
        json extDoc;
        {
            std::ifstream in(extensionsPath);
            if (in.is_open())
            {
                try
                {
                    in >> extDoc;
                }
                catch (const std::exception& e)
                {
                    core::Log::error(std::string("[RulesApply] extensions.json parse failed: ") + e.what());
                    extDoc = json::parse(EXTENSIONS_JSON_SKELETON);
                }
            }
            else
            {
                extDoc = json::parse(EXTENSIONS_JSON_SKELETON);
                core::Log::info("[RulesApply] extensions.json missing -> created skeleton");
            }
        }

        if (!extDoc.is_object())
            extDoc = json::parse(EXTENSIONS_JSON_SKELETON);

        if (!extDoc.contains("extensions") || !extDoc["extensions"].is_object())
            extDoc["extensions"] = json::object();

        if (!extDoc.contains("ignore") || !extDoc["ignore"].is_array())
            extDoc["ignore"] = json::array();

        // 2) Load rules (SAFE)
        const auto rules = loadRules(rulesPath);
        if (rules.empty())
            return;

        bool changed = false;
        auto& exts = extDoc["extensions"];

        // Ensure every extension referenced by rules exists and is consistent
        for (const auto& rule : rules)
        {
            for (const auto& extRaw : rule.match.extensions)
            {
                const std::string ext = normalizeExtension(extRaw);
                if (ext.empty())
                    continue;

                if (!exts.contains(ext) || !exts[ext].is_object())
                {
                    exts[ext] = json{{"kind", "Unknown"}, {"status", "auto"}};
                    changed = true;
                }

                const std::string kindStr = techKindToString(rule.set.techKind);

                // kind
                const std::string currentKind = exts[ext].value("kind", "Unknown");
                if (currentKind != kindStr)
                {
                    exts[ext]["kind"] = kindStr;
                    changed = true;
                }

                // status
                const std::string currentStatus = exts[ext].value("status", "auto");
                if (currentStatus != "auto")
                {
                    exts[ext]["status"] = "auto";
                    changed = true;
                }
            }
        }

        if (changed)
        {
            if (writeJsonAtomic(extensionsPath, extDoc))
                core::Log::info("[RulesApply] Applied discovery rules to extensions.json");
            else
                core::Log::error("[RulesApply] Failed to write extensions.json");
        }
    }
    catch (const std::exception& e)
    {
        core::Log::error(std::string("[RulesApply] EXCEPTION: ") + e.what());
    }
    catch (...)
    {
        core::Log::error("[RulesApply] UNKNOWN EXCEPTION");
    }
}

} // namespace core::rules
