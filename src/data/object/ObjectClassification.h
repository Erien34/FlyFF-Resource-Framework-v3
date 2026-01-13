#pragma once
#include <string>
#include <vector>

namespace data::object
{

enum class ObjectDecision
{
    Keep,
    Modernize,
    Refactor,
    Kill,
    Ignore
};

struct ObjectClassification
{
    std::string objectName;
    ObjectDecision decision;

    // Erklärungen (für Logs, UI, Simulation)
    std::vector<std::string> reasons;
};

inline const char* toString(ObjectDecision d)
{
    switch (d)
    {
    case ObjectDecision::Keep:       return "Keep";
    case ObjectDecision::Modernize:  return "Modernize";
    case ObjectDecision::Refactor:   return "Refactor";
    case ObjectDecision::Kill:       return "Kill";
    case ObjectDecision::Ignore:       return "Ignore";
    }
    return "Unknown";
}

}
