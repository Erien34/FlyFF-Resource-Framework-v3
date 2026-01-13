#pragma once
#include <unordered_map>
#include <string>

#include "data/object/ObjectCandidate.h"

namespace data::discovery
{

struct ObjectDiscoveryReport
{
    std::unordered_map<std::string, data::object::ObjectCandidate> objects;

    size_t totalObjects() const
    {
        return objects.size();
    }
};

} // namespace data::discovery::object
