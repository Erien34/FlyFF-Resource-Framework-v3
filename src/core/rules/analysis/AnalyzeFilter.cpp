#include "AnalyzeFilter.h"

#include <algorithm>

namespace core::rules::analysis
{

using data::global::ClassifiedFile;
using data::discovery::SchematicClassification;
using data::discovery::SchematicDomain;
using data::discovery::SchematicTag;

static bool containsDomain(
    const SchematicClassification& sc,
    SchematicDomain d)
{
    return std::find(sc.domains.begin(), sc.domains.end(), d) != sc.domains.end();
}

static bool containsTag(
    const SchematicClassification& sc,
    SchematicTag t)
{
    return std::find(sc.tags.begin(), sc.tags.end(), t) != sc.tags.end();
}

std::vector<const data::global::ClassifiedFile*>
AnalyzeFilterExecutor::apply(
    const std::vector<data::global::ClassifiedFile>& files,
    const data::global::DiscoveryStore& discovery,
    const AnalyzeFilter& filter)
{
    std::vector<const ClassifiedFile*> out;
    out.reserve(256);

    for (const auto& cf : files)
    {
        if (cf.domain != filter.classify)
            continue;

        const auto& path = cf.entry.absolutePath;

        auto it = discovery.activeSchematicDomains.find(path);
        if (it == discovery.activeSchematicDomains.end())
            continue;

        const auto& sc = it->second;

        if (!containsDomain(sc, filter.domain))
            continue;

        if (filter.tag.has_value() &&
            !containsTag(sc, *filter.tag))
            continue;

        out.push_back(&cf);
    }

    return out;
}

} // namespace core::rules::analysis
