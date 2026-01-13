#include "SchematicDomainDiscovery.h"

#include "log/Log.h"
#include "helper/Helper.h"
#include "json.hpp"

#include <filesystem>
#include <fstream>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <cctype>

namespace fs = std::filesystem;
using json = nlohmann::json;

namespace core::discovery
{
    using data::discovery::SchematicDomain;
    using data::discovery::SchematicTag;
    using data::discovery::SchematicClassification;

    // -----------------------------
    // config model (internal)
    // -----------------------------
    struct TagRule
    {
        SchematicTag tag = SchematicTag::Unknown;
        std::vector<std::string> keywords; // already normalized
    };

    struct DomainRule
    {
        SchematicDomain domain = SchematicDomain::Unknown;
        std::vector<std::string> keywords; // normalized
        std::vector<TagRule> tags;
    };

    // -----------------------------
    // helpers
    // -----------------------------
    static std::string lower(std::string s)
    {
        std::transform(s.begin(), s.end(), s.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return s;
    }

    static bool containsAny(const std::string& haystack, const std::vector<std::string>& keys)
    {
        for (const auto& k : keys)
        {
            if (!k.empty() && haystack.find(k) != std::string::npos)
                return true;
        }
        return false;
    }

    static SchematicDomain domainFromString(const std::string& sRaw)
    {
        const auto s = lower(sRaw);
        if (s == "gameplay") return SchematicDomain::Gameplay;
        if (s == "ui")       return SchematicDomain::UI;
        if (s == "engine")   return SchematicDomain::Engine;
        if (s == "audio")    return SchematicDomain::Audio;
        if (s == "network")  return SchematicDomain::Network;
        if (s == "social")   return SchematicDomain::Social;
        return SchematicDomain::Unknown;
    }

    static SchematicTag tagFromString(const std::string& sRaw)
    {
        const auto s = lower(sRaw);
        if (s == "world")  return SchematicTag::World;
        if (s == "item")   return SchematicTag::Item;
        if (s == "skill")  return SchematicTag::Skill;
        if (s == "effect") return SchematicTag::Effect;
        if (s == "quest")  return SchematicTag::Quest;

        if (s == "ui")     return SchematicTag::UI;
        if (s == "hud")    return SchematicTag::HUD;
        if (s == "menu")   return SchematicTag::Menu;

        if (s == "render") return SchematicTag::Render;
        if (s == "sound")  return SchematicTag::Sound;
        if (s == "input")  return SchematicTag::Input;

        return SchematicTag::Unknown;
    }

    static std::vector<DomainRule> loadRules(const std::string& path)
    {
        std::ifstream in(path);
        json doc;
        in >> doc;

        std::vector<DomainRule> out;

        if (!doc.contains("domains") || !doc["domains"].is_object())
            return out;

        for (auto& [domainName, domainObj] : doc["domains"].items())
        {
            DomainRule dr;
            dr.domain = domainFromString(domainName);

            if (domainObj.contains("keywords") && domainObj["keywords"].is_array())
            {
                for (const auto& k : domainObj["keywords"])
                    if (k.is_string()) dr.keywords.push_back(lower(k.get<std::string>()));
            }

            if (domainObj.contains("tags") && domainObj["tags"].is_object())
            {
                for (auto& [tagName, tagKeys] : domainObj["tags"].items())
                {
                    TagRule tr;
                    tr.tag = tagFromString(tagName);

                    if (tagKeys.is_array())
                    {
                        for (const auto& k : tagKeys)
                            if (k.is_string()) tr.keywords.push_back(lower(k.get<std::string>()));
                    }

                    // only keep meaningful rules
                    if (tr.tag != SchematicTag::Unknown && !tr.keywords.empty())
                        dr.tags.push_back(std::move(tr));
                }
            }

            if (dr.domain != SchematicDomain::Unknown)
                out.push_back(std::move(dr));
        }

        return out;
    }

    static std::string readPeekText(const fs::path& p, size_t maxBytes)
    {
        std::ifstream in(p, std::ios::binary);
        if (!in) return {};

        std::string buf;
        buf.resize(maxBytes);

        in.read(buf.data(), static_cast<std::streamsize>(maxBytes));
        buf.resize(static_cast<size_t>(in.gcount()));

        // best effort: convert to lower; keep binary noise harmless
        return lower(buf);
    }

    // -----------------------------
    // module
    // -----------------------------
    SchematicDomainDiscovery::SchematicDomainDiscovery(data::global::ProjectContext& ctx)
        : m_ctx(ctx)
    {
    }

    void SchematicDomainDiscovery::run()
    {
        try
        {
            if (!m_ctx.fileIndexBuilt)
            {
                Log::info("[SchematicDomainDiscovery] Waiting for FileIndex");
                return;
            }

            // Optional: add a flag like m_ctx.schematicDomainsDiscovered
            // to avoid reruns; for now we recompute safely.

            const std::string configPath =
                m_ctx.projectRoot + "/data/internal/classify/schematic_domains.json";

            if (!fs::exists(configPath))
            {
                Log::error("[SchematicDomainDiscovery] schematic_domains.json missing");
                return;
            }

            const auto rules = loadRules(configPath);
            if (rules.empty())
            {
                Log::info("[SchematicDomainDiscovery] No rules loaded (empty config)");
                return;
            }

            // Clear previous run (safe: discovery output)
            m_ctx.discovery.schematicDomains.clear();

            size_t matchedFiles = 0;

            const auto& files = m_ctx.fileIndex.files;

            for (size_t i = 0; i < files.size(); ++i)
            {
                const auto& file = files[i];

                if (file.extension.empty())
                    continue;

                std::filesystem::path p(file.absolutePath);
                if (p.empty())
                    continue;

                std::string haystack;
                haystack += lower(p.filename().string());
                haystack += " ";
                haystack += lower(p.parent_path().filename().string());

                if (std::filesystem::exists(p))
                {
                    haystack += " ";
                    haystack += readPeekText(p, 4096);
                }

                data::discovery::SchematicClassification cls;

                for (const auto& dr : rules)
                {
                    if (!dr.keywords.empty() && !containsAny(haystack, dr.keywords))
                        continue;

                    cls.domains.push_back(dr.domain);

                    for (const auto& tr : dr.tags)
                    {
                        if (containsAny(haystack, tr.keywords))
                            cls.tags.push_back(tr.tag);
                    }
                }

                if (!cls.domains.empty() || !cls.tags.empty())
                {
                    m_ctx.discovery.schematicDomainsByPath[file.absolutePath] = cls;
                    m_ctx.discovery.schematicDomains[i] = std::move(cls);
                    matchedFiles++;                    
                }
            }

            Log::info("[SchematicDomainDiscovery] Classified files: " + std::to_string(matchedFiles));
        }
        catch (const std::exception& e)
        {
            Log::error(std::string("[SchematicDomainDiscovery] EXCEPTION: ") + e.what());
        }
        catch (...)
        {
            Log::error("[SchematicDomainDiscovery] UNKNOWN EXCEPTION");
        }
    }

} // namespace core::discovery
