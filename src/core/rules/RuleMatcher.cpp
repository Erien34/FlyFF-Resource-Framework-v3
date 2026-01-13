#include "core/rules/RuleMatcher.h"
#include "helper/Helper.h"

#include <algorithm>

using namespace core::helper;
namespace core::rules
{

bool isCoveredByRule(const Rule& rule,
                     const data::global::FileEntry& entry,
                     data::global::TechKind expectedKind)
{
    if (rule.set.techKind != expectedKind)
        return false;

    const std::string ext = normalizeExtension(entry.extension);

    for (const auto& e : rule.match.extensions)
    {
        if (normalizeExtension(e) == ext)
            return true;
    }
    return false;
}

} // namespace core::rules
