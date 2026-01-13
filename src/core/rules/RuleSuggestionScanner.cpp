#include "RuleSuggestionScanner.h"
#include "RuleMatcher.h"
#include "log/Log.h"
#include "json.hpp"
#include "helper/Helper.h"

#include <fstream>
#include <unordered_set>

using json = nlohmann::json;
using namespace data::global;

namespace core::rules
{
extern std::vector<Rule> loadRules(const std::string&);

RuleSuggestionScanner::RuleSuggestionScanner(ProjectContext& ctx)
    : m_ctx(ctx)
{
}

void RuleSuggestionScanner::run()
{
    try
    {
        core::Log::info("[RuleSuggestion] Scanning for promotable manual entries");

        const std::string extensionsPath =
            m_ctx.projectRoot + "/data/internal/classify/extensions.json";
        const std::string rulesPath =
            m_ctx.projectRoot + "/data/internal/classify/rules.json";

        json extDoc;
        {
            std::ifstream in(extensionsPath);
            if (!in.is_open())
            {
                core::Log::error("[RuleSuggestion] Failed to read extensions.json");
                return;
            }

            try { in >> extDoc; }
            catch (const std::exception& e)
            {
                core::Log::error(std::string("[RuleSuggestion] Failed to parse extensions.json: ") + e.what());
                return;
            }
        }

        if (!extDoc.contains("extensions") || !extDoc["extensions"].is_object())
        {
            core::Log::error("[RuleSuggestion] extensions missing or not object");
            return;
        }

        auto rules = loadRules(rulesPath);

        size_t suggestions = 0;
        auto& exts = extDoc["extensions"];

        for (auto it = exts.begin(); it != exts.end(); ++it)
        {
            const std::string ext = it.key();
            json& info = it.value();

            if (!info.is_object())
                continue;

            const std::string status = info.value("status", "auto");
            if (status != "manual")
                continue;

            const std::string kindStr = info.value("kind", "Unknown");
            if (kindStr == "Unknown")
                continue;

            TechKind kind = helper::parseTechKind(kindStr);
            if (kind == TechKind::Unknown)
                continue;

            FileEntry fake;
            fake.extension = ext;

            bool covered = false;
            for (const auto& rule : rules)
            {
                if (isCoveredByRule(rule, fake, kind))
                {
                    covered = true;
                    break;
                }
            }

            if (!covered)
            {
                core::Log::info(
                    "[RuleSuggestion] " + kindStr +
                    "-extension: " + ext +
                    " (manual, no rule)");
                ++suggestions;
            }
        }

        if (suggestions == 0)
            core::Log::info("[RuleSuggestion] No promotable entries found");
        else
            core::Log::info(
                "[RuleSuggestion] " + std::to_string(suggestions) +
                " promotable extensions found");
    }
    catch (const std::exception& e)
    {
        core::Log::error(std::string("[RuleSuggestion] EXCEPTION: ") + e.what());
    }
    catch (...)
    {
        core::Log::error("[RuleSuggestion] UNKNOWN EXCEPTION");
    }
}
}
