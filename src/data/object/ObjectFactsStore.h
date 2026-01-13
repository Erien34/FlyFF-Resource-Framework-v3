#pragma once

#include <unordered_map>
#include <string>

#include "data/object/ObjectFacts.h"

namespace data::object
{

struct ObjectFactsStore
{
    std::unordered_map<std::string, ObjectFacts> facts;

    bool built = false;

    void clear()
    {
        facts.clear();
    }

    bool empty() const
    {
        return facts.empty();
    }

    std::size_t size() const
    {
        return facts.size();
    }

    ObjectFacts* find(const std::string& name)
    {
        auto it = facts.find(name);
        return it != facts.end() ? &it->second : nullptr;
    }

    const ObjectFacts* find(const std::string& name) const
    {
        auto it = facts.find(name);
        return it != facts.end() ? &it->second : nullptr;
    }
};

} // namespace data::object
