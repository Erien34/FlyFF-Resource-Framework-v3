#pragma once

#include <vector>
#include <optional>

#include "data/global/ClassifiedFile.h"
#include "core/rules/analysis/AnalyzeFilter.h"

namespace core::rules::analysis
{

struct AnalyzeProfile
{
    const char* name;
    AnalyzeFilter filter;

    enum class Target
    {
        Text,
        Source
    } target;
};

// Zentrale Zugriffsfunktion
const std::vector<AnalyzeProfile>& getAnalyzeProfiles();

} // namespace core::rules::analysis
