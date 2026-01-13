#pragma once
#include <vector>
#include "data/global/ClassifiedFile.h"
#include "global/HashCache.h"

namespace core::classify
{
void deduplicateByContent(
    std::vector<data::global::ClassifiedFile>& files,
    data::global::HashCache& hashCache);
}
