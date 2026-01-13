#pragma once

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace data::relations
{

struct CallGraph
{
    // caller -> set of callees
    std::unordered_map<std::string, std::unordered_set<std::string>> calls;

    // callee -> set of callers
    std::unordered_map<std::string, std::unordered_set<std::string>> calledBy;

    void addEdge(const std::string& caller, const std::string& callee)
    {
        if (caller.empty() || callee.empty())
            return;
        if (caller == callee)
            return;

        calls[caller].insert(callee);
        calledBy[callee].insert(caller);
    }

    std::vector<std::string> callersOf(const std::string& fn) const
    {
        std::vector<std::string> out;
        auto it = calledBy.find(fn);
        if (it == calledBy.end())
            return out;

        out.reserve(it->second.size());
        for (const auto& s : it->second)
            out.push_back(s);

        return out;
    }

    std::vector<std::string> calleesOf(const std::string& fn) const
    {
        std::vector<std::string> out;
        auto it = calls.find(fn);
        if (it == calls.end())
            return out;

        out.reserve(it->second.size());
        for (const auto& s : it->second)
            out.push_back(s);

        return out;
    }
};

} // namespace data::relations
