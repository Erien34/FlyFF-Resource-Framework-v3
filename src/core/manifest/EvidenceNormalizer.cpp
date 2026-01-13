#include "EvidenceNormalizer.h"
#include <algorithm>
#include <cctype>

namespace core::manifest
{
    static inline void ltrim_inplace(std::string& s)
    {
        s.erase(s.begin(), std::find_if(s.begin(), s.end(),
            [](unsigned char ch){ return !std::isspace(ch); }));
    }

    static inline void rtrim_inplace(std::string& s)
    {
        s.erase(std::find_if(s.rbegin(), s.rend(),
            [](unsigned char ch){ return !std::isspace(ch); }).base(), s.end());
    }

    std::string EvidenceNormalizer::trim(std::string s)
    {
        ltrim_inplace(s);
        rtrim_inplace(s);
        return s;
    }

    bool EvidenceNormalizer::isAlphaNum(char c)
    {
        unsigned char uc = static_cast<unsigned char>(c);
        return std::isalnum(uc) != 0;
    }

    bool EvidenceNormalizer::isIdentChar(char c)
    {
        return isAlphaNum(c) || c == '_' ;
    }

    std::string EvidenceNormalizer::toLower(std::string s)
    {
        std::transform(s.begin(), s.end(), s.begin(),
            [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
        return s;
    }

    bool EvidenceNormalizer::startsWith(const std::string& s, const std::string& p)
    {
        return s.size() >= p.size() && std::equal(p.begin(), p.end(), s.begin());
    }

    bool EvidenceNormalizer::endsWith(const std::string& s, const std::string& p)
    {
        return s.size() >= p.size() && std::equal(p.rbegin(), p.rend(), s.rbegin());
    }

    // Removes obvious syntactic noise but keeps identifier characters and separators.
    std::string EvidenceNormalizer::stripNoise(std::string s)
    {
        // normalize separators that appear in C++ evidence
        // keep: letters, digits, underscore; everything else becomes a space
        for (char& c : s)
        {
            if (!isIdentChar(c))
                c = ' ';
        }
        // collapse spaces
        std::string out;
        out.reserve(s.size());
        bool prevSpace = false;
        for (char c : s)
        {
            bool space = (c == ' ');
            if (space)
            {
                if (!prevSpace) out.push_back(' ');
                prevSpace = true;
            }
            else
            {
                out.push_back(c);
                prevSpace = false;
            }
        }
        return trim(out);
    }

    // Best effort: pick the "most relevant" identifier from a full expression.
    // Example: "player->m_dwGuildId" -> "m_dwGuildId"
    // Example: "GetPlayerID()" -> "GetPlayerID"
    std::string EvidenceNormalizer::extractLastIdentifier(const std::string& s)
    {
        // After stripNoise, tokens are separated by spaces.
        // We take the last token that contains an alpha char.
        std::string clean = stripNoise(s);
        if (clean.empty())
            return {};

        std::string last;
        size_t start = 0;
        while (start < clean.size())
        {
            size_t end = clean.find(' ', start);
            if (end == std::string::npos) end = clean.size();
            std::string tok = clean.substr(start, end - start);

            bool hasAlpha = std::any_of(tok.begin(), tok.end(),
                [](unsigned char c){ return std::isalpha(c) != 0; });

            if (hasAlpha)
                last = tok;

            start = end + 1;
        }
        return last.empty() ? clean : last;
    }

    // Strip "Get"/"Set"/"Is"/"Has" accessors at the beginning (case-sensitive in input;
    // we'll apply this on original-ish token before lowercasing the final).
    std::string EvidenceNormalizer::stripAccessors(std::string s)
    {
        // handle common accessor verbs
        // Note: we do NOT remove "get" if the identifier is just "get" etc.
        const std::vector<std::string> verbs = {
            "Get", "Set", "Is", "Has", "Find", "Resolve", "Build", "Create", "Load"
        };

        for (const auto& v : verbs)
        {
            if (startsWith(s, v) && s.size() > v.size())
            {
                // ensure next char is uppercase or '_' to avoid stripping words like "Getsomething" incorrectly
                char next = s[v.size()];
                if (std::isupper(static_cast<unsigned char>(next)) || next == '_')
                    return s.substr(v.size());
            }
        }
        return s;
    }

    // Strip technical prefixes (Hungarian / member prefixes).
    std::string EvidenceNormalizer::stripCommonPrefixes(std::string s)
    {
        // Order matters: longer first
        const std::vector<std::string> prefixes = {
            "m_dw", "m_n", "m_b", "m_p", "m_sz", "m_",    // members
            "dw", "n", "b", "p", "sz", "k", "u", "i"      // Hungarian-ish
        };

        // Apply repeatedly but only if we keep at least 2 chars after stripping
        bool changed = true;
        while (changed)
        {
            changed = false;
            for (const auto& pfx : prefixes)
            {
                if (startsWith(s, pfx) && s.size() > pfx.size() + 1)
                {
                    s = s.substr(pfx.size());
                    changed = true;
                    break;
                }
            }
        }
        return s;
    }

    std::string EvidenceNormalizer::stripCommonSuffixes(std::string s)
    {
        const std::vector<std::string> suffixes = {
            "_t", "_ptr", "ptr", "_ref", "ref"
        };

        for (const auto& sfx : suffixes)
        {
            if (endsWith(s, sfx) && s.size() > sfx.size() + 1)
            {
                s = s.substr(0, s.size() - sfx.size());
                break;
            }
        }
        return s;
    }

    // Split CamelCase, snake_case, digits boundaries.
    // Output lowercased parts.
    std::vector<std::string> EvidenceNormalizer::splitIdentifier(const std::string& ident)
    {
        std::vector<std::string> parts;
        std::string cur;

        auto flush = [&]()
        {
            if (!cur.empty())
            {
                parts.push_back(toLower(cur));
                cur.clear();
            }
        };

        for (size_t i = 0; i < ident.size(); ++i)
        {
            char c = ident[i];

            if (c == '_')
            {
                flush();
                continue;
            }

            bool isUpper = std::isupper(static_cast<unsigned char>(c)) != 0;
            bool isLower = std::islower(static_cast<unsigned char>(c)) != 0;
            bool isDigit = std::isdigit(static_cast<unsigned char>(c)) != 0;

            if (!cur.empty())
            {
                char prev = ident[i - 1];
                bool prevLower = std::islower(static_cast<unsigned char>(prev)) != 0;
                bool prevDigit = std::isdigit(static_cast<unsigned char>(prev)) != 0;

                // boundary: lower -> upper  (playerId)
                if (prevLower && isUpper)
                    flush();

                // boundary: letter -> digit OR digit -> letter
                if ((!prevDigit && isDigit) || (prevDigit && !isDigit))
                    flush();
            }

            cur.push_back(c);
        }
        flush();

        // remove trivial filler parts if they appear standalone after stripping
        // (rare but helps against leftover "m" etc.)
        parts.erase(std::remove_if(parts.begin(), parts.end(),
            [](const std::string& p){ return p == "m" || p == "dw" || p == "p"; }), parts.end());

        return parts;
    }

    static std::string detectContext(const std::string& lower)
    {
        // Reihenfolge ist wichtig (spezifisch → allgemein)
        if (lower.find("enterworld") != std::string::npos) return "spawncontext";
        if (lower.find("spawn")     != std::string::npos) return "spawncontext";

        if (lower.find("world")     != std::string::npos) return "worldcontext";
        if (lower.find("map")       != std::string::npos) return "mapcontext";
        if (lower.find("region")    != std::string::npos) return "mapcontext";
        if (lower.find("channel")   != std::string::npos) return "channelcontext";

        return {};
    }

    NormalizedEvidence EvidenceNormalizer::normalize(const std::string& ev)
    {
        NormalizedEvidence out;
        out.raw = ev;

        // ---- Phase 3: Context detection (early & semantic) ----
        std::string lower = toLower(ev);
        std::string ctx = detectContext(lower);
        if (!ctx.empty())
        {
            out.head = ctx;
            out.normalized = ctx;
            return out;
        }

        // 1) pick most relevant identifier from expression
        std::string head = extractLastIdentifier(ev);

        // 2) strip accessor verbs (Get/Set/Is/Has/...)
        head = stripAccessors(head);

        // 3) strip common member/hungarian prefixes
        head = stripCommonPrefixes(head);

        // 4) strip common suffixes
        head = stripCommonSuffixes(head);

        out.head = head;

        // 5) split into parts
        out.parts = splitIdentifier(head);

        // 6) canonical normalized token: join parts w/o separator
        // e.g. {"guild","id"} -> "guildid"
        std::string norm;
        for (const auto& p : out.parts)
            norm += p;

        // fallback: if split fails, just alnum-lower everything
        if (norm.empty())
        {
            std::string raw2 = toLower(head);
            raw2.erase(std::remove_if(raw2.begin(), raw2.end(),
                [](unsigned char c){ return !std::isalnum(c); }), raw2.end());
            norm = raw2;
        }

        out.normalized = norm;
        return out;
    }

    std::string EvidenceNormalizer::norm(const std::string& ev)
    {
        return normalize(ev).normalized;
    }
}
