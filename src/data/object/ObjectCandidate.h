#pragma once
#include <string>
#include <unordered_set>

namespace data::object
{

struct ObjectCandidate
{
    std::string name;        // z.B. CParty, CPlayer, MailBox
    std::string originFile;  // erste Fundstelle

    bool isClass  = false;
    bool isStruct = false;

    // Hinweise (keine Interpretation!)
    bool hasCreate      = false;
    bool hasDestroy     = false;
    bool hasUpdate      = false;
    bool hasLoad        = false;
    bool hasNetwork     = false;
    bool hasPersistence = false;

    std::unordered_set<std::string> methods;
    std::unordered_set<std::string> fields;
};

} // namespace core::object
