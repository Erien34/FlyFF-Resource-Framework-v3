#pragma once

#include <unordered_map>
#include <vector>
#include <string>

#include "data/global/FunctionEntry.h"

namespace data::global
{

struct FunctionIndexStore
{
    // canonicalName -> canonical function
    std::unordered_map<std::string, FunctionEntry> functions;

    // rawName -> canonicalName
    std::unordered_map<std::string, std::string> aliasMap;

    void clear()
    {
        functions.clear();
        aliasMap.clear();
    }

    bool empty() const
    {
        return functions.empty();
    }

    std::size_t size() const
    {
        return functions.size();
    }

    FunctionEntry* find(const std::string& canonical)
    {
        auto it = functions.find(canonical);
        return it != functions.end() ? &it->second : nullptr;
    }
};

} // namespace data::global
