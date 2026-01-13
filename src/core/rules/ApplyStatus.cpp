#include "ApplyStatus.h"
#include "RuleMatcher.h"
#include "Rule.h"
#include "log/Log.h"
#include "json.hpp"
#include "helper/Helper.h"

#include <fstream>

using json = nlohmann::json;
using namespace data::global;


namespace core::rules
{
extern std::vector<Rule> loadRules(const std::string&);

RuleAutoStatusApplier::RuleAutoStatusApplier(ProjectContext& ctx)
    : m_ctx(ctx)
{
}

void RuleAutoStatusApplier::run()
{
    try
    {
        const std::string extensionsPath =
            m_ctx.projectRoot + "/data/internal/classify/extensions.json";
        const std::string rulesPath =
            m_ctx.projectRoot + "/data/internal/classify/rules.json";

        json extDoc;
        {
            std::ifstream in(extensionsPath);
            if (!in.is_open())
                return;

            try { in >> extDoc; }
            catch (const std::exception& e)
            {
                core::Log::error(std::string("[RuleAuto] Failed to parse extensions.json: ") + e.what());
                return;
            }
        }

        if (!extDoc.contains("extensions") || !extDoc["extensions"].is_object())
            return;

        auto rules = loadRules(rulesPath);
        if (rules.empty())
            return;

        bool changed = false;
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
            TechKind kind = helper::parseTechKind(kindStr);
            if (kind == TechKind::Unknown)
                continue;

            FileEntry fake;
            fake.extension = ext;

            for (const auto& rule : rules)
            {
                if (isCoveredByRule(rule, fake, kind))
                {
                    info["status"] = "auto";
                    changed = true;

                    core::Log::info(
                        "[RuleAuto] Extension '" + ext +
                        "' now auto (covered by rule '" + rule.id + "')");
                    break;
                }
            }
        }

        if (changed)
        {
            if (!helper::writeJsonAtomic(extensionsPath, extDoc))
                core::Log::error("[RuleAuto] Failed to write extensions.json");
        }
    }
    catch (const std::exception& e)
    {
        core::Log::error(std::string("[RuleAuto] EXCEPTION: ") + e.what());
    }
    catch (...)
    {
        core::Log::error("[RuleAuto] UNKNOWN EXCEPTION");
    }
}
}
