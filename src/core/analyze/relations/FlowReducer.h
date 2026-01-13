#pragma once

#include <vector>
#include <string>

#include "data/relations/RuntimeFlow.h"

namespace core::analyze::relations
{

class FlowReducer
{
public:
    static std::vector<data::relations::RuntimeCreationFlow>
    reduce(const std::vector<data::relations::RuntimeCreationFlow>& flows);

private:
    static std::string normalizeFunction(const std::string& fn);
    static std::string detectCreationKind(const std::string& fn);

    static std::string shortName(const std::string& fn);
    static bool contains(const std::string& s, const std::string& needle);
};

}
