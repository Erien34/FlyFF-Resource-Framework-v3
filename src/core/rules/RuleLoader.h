#pragma once

#include <string>
#include <vector>

#include "core/rules/Rule.h"

namespace core::rules
{

// Loads rules from a json file.
// File format:
// {
//   "meta": {...},
//   "rules": [ { "id": "...", "match": { "extension": ["dds"] }, "set": {"techKind":"Image"} } ]
// }
std::vector<Rule> loadRules(const std::string& path);

} // namespace core::rules
