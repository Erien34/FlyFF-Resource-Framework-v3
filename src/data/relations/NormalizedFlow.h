#pragma once

#include <string>
#include <vector>

namespace data::relations
{

struct NormalizedNode
{
    std::string role;      // z.B. "ItemCreationCore", "QuestFlow"
    int depth = 0;
};

struct NormalizedFlow
{
    std::string runtimeType;     // "Item"
    std::string creationKind;    // "Drop", "Quest", "Script", ...
    std::vector<NormalizedNode> chain;
};

}
