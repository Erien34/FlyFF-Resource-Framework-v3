#pragma once

#include "core/rules/Rule.h"
#include "data/global/FileIndexStore.h"

namespace core::rules
{

// Neutral helper: does this rule cover this file for this TechKind?
// Reusable for all rule passes.
bool isCoveredByRule(const Rule& rule,
                     const data::global::FileEntry& entry,
                     data::global::TechKind expectedKind);

} // namespace core::rules
