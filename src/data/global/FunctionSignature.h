#pragma once

#include <string>
#include <vector>

namespace data::global
{

struct FunctionSignature
{
    std::string returnType;
    std::string name;
    std::vector<std::string> parameters;

    bool isDeclaration = false;
    bool isDefinition  = false;
};

}
