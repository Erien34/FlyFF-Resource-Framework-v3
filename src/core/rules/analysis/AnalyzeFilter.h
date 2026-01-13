#pragma once

#include <vector>
#include <optional>

// 🔑 echte Projekt-Typen
#include "data/global/ClassifiedFile.h"
#include "data/discovery/SchematicClassification.h"
#include "global/DiscoveryStore.h"

namespace core::rules::analysis
{

struct AnalyzeFilter
{
    data::global::ClassifyDomain classify;
    data::discovery::SchematicDomain domain;
    std::optional<data::discovery::SchematicTag> tag;
};

class AnalyzeFilterExecutor
{
public:
    static std::vector<const data::global::ClassifiedFile*> apply(
        const std::vector<data::global::ClassifiedFile>& files,
        const data::global::DiscoveryStore& discovery,
        const AnalyzeFilter& filter
        );
};

} // namespace core::rules::analysis
