// CallGraphBuilder.cpp
#include "CallGraphBuilder.h"

#include <cctype>
#include <algorithm>

using namespace core::analyze::relations;

CallGraphBuilder::CallGraphBuilder(const data::global::FunctionIndexStore& index)
    : m_index(index)
{}

data::relations::CallGraph CallGraphBuilder::build()
{
    data::relations::CallGraph graph;

    // ------------------------------------------------------------
    // 1) Canonical-Namen sammeln + ShortName -> Canonical Mapping
    // ------------------------------------------------------------
    std::unordered_set<std::string> known;
    std::unordered_map<std::string, std::vector<std::string>> shortToCanon;

    known.reserve(m_index.functions.size());
    shortToCanon.reserve(m_index.functions.size() / 4);

    for (const auto& [canonName, _] : m_index.functions)
    {
        known.insert(canonName);

        const std::string sn = shortNameOf(canonName);
        shortToCanon[sn].push_back(canonName);
    }

    // Optional: deterministisch machen (stabile Reihenfolge)
    for (auto& [sn, vec] : shortToCanon)
        std::sort(vec.begin(), vec.end());

    // ------------------------------------------------------------
    // 2) Über alle canonical Funktionsdefinitionen laufen
    // ------------------------------------------------------------
    for (const auto& [callerCanon, entry] : m_index.functions)
    {
        if (!entry.signature.isDefinition || entry.definition == nullptr)
            continue;

        const auto content = toString(*entry.definition);
        if (content.empty())
            continue;

        std::string callerRaw = callerCanon;
        for (const auto& [raw, canon] : m_index.aliasMap)
        {
            if (canon == callerCanon) { callerRaw = raw; break; }
        }

        const auto body = extractBodyForFunction(content, callerRaw);
        if (body.empty())
            continue;

        const auto callees = extractCalledNames(body);

        for (const auto& rawCallee : callees)
        {
            if (rawCallee.empty())
                continue;

            // ----------------------------------------------------
            // 3) Garbage / Keywords filtern
            // ----------------------------------------------------
            if (isLikelyKeyword(rawCallee))
                continue;

            if (rawCallee.size() < 2)
                continue;

            bool hasAlpha = false;
            for (char c : rawCallee)
            {
                if (std::isalpha((unsigned char)c))
                {
                    hasAlpha = true;
                    break;
                }
            }
            if (!hasAlpha)
                continue;

            // ----------------------------------------------------
            // 4) rawCallee -> canonical callee auflösen
            // ----------------------------------------------------
            // a) aliasMap raw->canonical (falls jemand den rohen Namen im Code hat)
            {
                auto itA = m_index.aliasMap.find(rawCallee);
                if (itA != m_index.aliasMap.end())
                {
                    const std::string& canon = itA->second;
                    if (known.find(canon) != known.end())
                    {
                        graph.addEdge(callerCanon, canon);
                        continue;
                    }
                }
            }

            // b) exact canonical match
            if (known.find(rawCallee) != known.end())
            {
                graph.addEdge(callerCanon, rawCallee);
                continue;
            }

            // c) shortName match (z.B. LoadQuestDestination)
            // d) "__Foo" -> "Foo"
            const std::string canonCallee = resolveCanonicalCallee(rawCallee, shortToCanon);
            if (!canonCallee.empty())
            {
                graph.addEdge(callerCanon, canonCallee);
                continue;
            }
        }
    }

    return graph;
}

// -------- helpers --------

std::string CallGraphBuilder::toString(const data::global::LoadedFile& f)
{
    if (f.rawData.empty())
        return {};

    const char* ptr = reinterpret_cast<const char*>(f.rawData.data());
    if (!ptr)
        return {};

    return std::string(ptr, f.rawData.size());
}

bool CallGraphBuilder::isNameChar(char c)
{
    return std::isalnum(static_cast<unsigned char>(c)) ||
           c == '_' || c == ':' || c == '~';
}

bool CallGraphBuilder::isLikelyKeyword(const std::string& name)
{
    static const std::unordered_set<std::string> bad = {
        "if","for","while","switch","return","sizeof","catch",
        "static_cast","reinterpret_cast","const_cast","dynamic_cast",
        "new","delete"
    };
    return bad.find(name) != bad.end();
}

std::string CallGraphBuilder::extractBodyForFunction(
    const std::string& content,
    const std::string& functionName
    )
{
    const std::string needle = functionName + "(";

    size_t pos = 0;
    while (true)
    {
        size_t hit = content.find(needle, pos);
        if (hit == std::string::npos)
            return {};

        // Wortgrenze check (verhindert FooCreateItem( wenn Suche CreateItem()
        if (hit > 0 && isNameChar(content[hit - 1]))
        {
            pos = hit + 1;
            continue;
        }

        // '{' muss vor ';' kommen (Definition, nicht Declaration/Call)
        size_t openParen = hit + functionName.size();
        size_t brace = content.find('{', openParen);
        if (brace == std::string::npos)
            return {};

        size_t semicolon = content.find(';', openParen);
        if (semicolon != std::string::npos && semicolon < brace)
        {
            pos = hit + 1;
            continue;
        }

        // Brace matching
        int depth = 0;
        size_t i = brace;
        for (; i < content.size(); ++i)
        {
            if (content[i] == '{') depth++;
            else if (content[i] == '}')
            {
                depth--;
                if (depth == 0)
                {
                    // body = zwischen { ... }
                    return content.substr(brace + 1, i - (brace + 1));
                }
            }
        }

        // unmatched → abort
        return {};
    }
}

std::vector<std::string> CallGraphBuilder::extractCalledNames(const std::string& body)
{
    std::vector<std::string> out;

    size_t pos = 0;
    while (true)
    {
        size_t openParen = body.find('(', pos);
        if (openParen == std::string::npos)
            break;

        pos = openParen + 1;

        if (openParen == 0)
            continue;

        size_t end = openParen;
        size_t start = end;

        // skip spaces before '('
        while (start > 0 && std::isspace(static_cast<unsigned char>(body[start - 1])))
            --start;

        end = start;

        // name chars backwards
        while (start > 0 && isNameChar(body[start - 1]))
            --start;

        if (start == end)
            continue;

        std::string name = body.substr(start, end - start);

        // Garbage-Filter
        if (name.size() < 2)
            continue;

        if (name == "void" || name == ")" || name == "}")
            continue;

        bool hasAlpha = false;
        for (char c : name)
        {
            if (std::isalpha(static_cast<unsigned char>(c)))
            {
                hasAlpha = true;
                break;
            }
        }
        if (!hasAlpha)
            continue;

        out.push_back(std::move(name));
    }

    return out;
}

std::string CallGraphBuilder::shortNameOf(const std::string& full)
{
    const auto p = full.rfind("::");
    if (p == std::string::npos)
        return full;
    return full.substr(p + 2);
}

std::string CallGraphBuilder::resolveCanonicalCallee(
    const std::string& rawCallee,
    const std::unordered_map<std::string, std::vector<std::string>>& shortToCanon
    ) const
{
    // 1) rawCallee kann schon sowas wie "Foo::Bar" sein -> shortName match
    {
        const std::string sn = shortNameOf(rawCallee);
        auto it = shortToCanon.find(sn);
        if (it != shortToCanon.end() && !it->second.empty())
        {
            // Wenn mehrere existieren: nimm deterministisch den ersten (sortiert)
            return it->second.front();
        }
    }

    // 2) "__Foo" -> "Foo"
    if (rawCallee.rfind("__", 0) == 0 && rawCallee.size() > 2)
    {
        const std::string stripped = rawCallee.substr(2);
        const std::string sn = shortNameOf(stripped);

        auto it2 = shortToCanon.find(sn);
        if (it2 != shortToCanon.end() && !it2->second.empty())
            return it2->second.front();
    }

    return {};
}
