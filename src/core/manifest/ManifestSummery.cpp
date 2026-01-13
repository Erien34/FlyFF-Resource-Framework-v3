#include "manifest/ManifestSummery.h"
#include "core/manifest/ManifestCoverage.h"

namespace core::manifest
{

int ManifestSummary::get(ManifestSection sec) const
{
    auto it = sections.find(sec);
    return (it != sections.end()) ? it->second.count : 0;
}

ManifestSummary buildManifestSummary(
    const ManifestCoverage& coverage)
{
    ManifestSummary s;

    for (const auto& [section, fields] : coverage.sections)
    {
        int total = 0;
        for (const auto& [_, entry] : fields)
            total += static_cast<int>(entry.hits);

        s.sections[section].count = total;
    }

    return s;
}

}
