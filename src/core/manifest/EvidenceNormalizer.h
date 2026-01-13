#pragma once
#include <string>
#include <vector>

namespace core::manifest
{
    struct NormalizedEvidence
    {
        std::string raw;          // original evidence
        std::string normalized;   // canonical, e.g. "guildid"
        std::string head;         // best-effort "last identifier", e.g. "GuildId"
        std::vector<std::string> parts; // split identifiers, lowercased, e.g. {"guild","id"}
    };

    class EvidenceNormalizer
    {
    public:
        // Main entry point
        static NormalizedEvidence normalize(const std::string& ev);

        // Convenience: only normalized string
        static std::string norm(const std::string& ev);

    private:
        static std::string trim(std::string s);
        static std::string stripNoise(std::string s);
        static std::string extractLastIdentifier(const std::string& s);
        static std::string stripAccessors(std::string s);
        static std::string stripCommonPrefixes(std::string s);
        static std::string stripCommonSuffixes(std::string s);

        static std::vector<std::string> splitIdentifier(const std::string& ident);
        static std::string toLower(std::string s);
        static bool isAlphaNum(char c);
        static bool isIdentChar(char c);
        static bool startsWith(const std::string& s, const std::string& p);
        static bool endsWith(const std::string& s, const std::string& p);
    };
}
