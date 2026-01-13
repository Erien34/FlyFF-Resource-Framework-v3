#pragma once
#include "relations/LoaderSignature.h"
#include <string>
#include <vector>

namespace data::relations
{
struct RuntimeFlowStep
{
    std::string stepName;
    std::vector<std::string> functions;
};

struct RuntimeFlow
{
    std::string domain;
    std::vector<RuntimeFlowStep> steps;
};

struct RuntimeBacktraceNode
{
    std::string function;
    std::vector<std::string> callers;
};

enum class RuntimeObjectKind
{
    Item,
    World,
    Monster,
    UI,
    Skill,
    Effect,
    Player,
    Account,

    Inventory,
    Party,
    Guild,
    Mail,
    QuestState,
    Pet,

    Unknown
};

struct RuntimeCreationFlow
{
    RuntimeObjectKind objectKind;
    std::string sinkFunction;
    std::vector<RuntimeBacktraceNode> chain;
};
}
