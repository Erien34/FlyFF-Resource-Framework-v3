#include "core/rules/RuleLoader.h"
#include "helper/Helper.h"

#include "json.hpp"

#include "log/Log.h"

#include <fstream>
#include <algorithm>

using json = nlohmann::json;
using namespace core::helper;

namespace core::rules
{

std::vector<Rule> loadRules(const std::string& path)
{
    std::vector<Rule> rules;

    std::ifstream in(path);
    if (!in.is_open())
    {
        core::Log::info("[Rules] rules.json not found – no rules loaded");
        return rules;
    }

    json doc;
    try
    {
        in >> doc;
    }
    catch (...)
    {
        core::Log::error("[Rules] Failed to parse rules.json");
        return rules;
    }

    if (!doc.contains("rules") || !doc["rules"].is_array())
        return rules;

    for (const auto& r : doc["rules"])
    {
        Rule rule;
        rule.id = r.value("id", "<unnamed>");

        if (r.contains("match") && r["match"].is_object()
            && r["match"].contains("extension") && r["match"]["extension"].is_array())
        {
            for (const auto& e : r["match"]["extension"])
            {
                if (!e.is_string()) continue;
                rule.match.extensions.push_back(normalizeExtension(e.get<std::string>()));
            }
        }

        if (r.contains("set") && r["set"].is_object())
        {
            const std::string kind = r["set"].value("techKind", "Unknown");
            rule.set.techKind = parseTechKind(kind);
        }

        rules.push_back(std::move(rule));
    }

    core::Log::info("[Rules] Loaded " + std::to_string(rules.size()) + " rules");
    return rules;
}

} // namespace core::rules
