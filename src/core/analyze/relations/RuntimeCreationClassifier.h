#pragma once

#include <unordered_map>
#include <vector>
#include <string>

#include "data/relations/RuntimeFlow.h"
#include "data/relations/RuntimeCreationAuthority.h"

namespace core::analyze::relations
{

using RuntimeCreationGroups =
    std::unordered_map<
        data::relations::RuntimeCreationAuthority,
        std::vector<const data::relations::RuntimeCreationFlow*>
    >;

class RuntimeCreationClassifier
{
public:
    static RuntimeCreationGroups classify(
        const std::vector<data::relations::RuntimeCreationFlow>& flows
    );

private:
    static data::relations::RuntimeCreationAuthority
    classifyFlow(const data::relations::RuntimeCreationFlow& flow);

    static bool contains(
        const std::string& haystack,
        const std::string& needle
    );
};

}
