#pragma once

#include <unordered_map>
#include <string>
#include "FunctionEntry.h"

namespace data::global
{

struct FunctionMap
{
    // key = function name (später ggf. mangled / qualified)
    std::unordered_map<std::string, FunctionEntry> functions;
};

}
