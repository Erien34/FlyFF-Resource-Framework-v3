#pragma once
#include <string>
#include <cstdint>
#include "data/global/HashCache.h"

namespace core::helper
{
uint64_t hashFileContent(const std::string& path);

uint64_t hashFileCached(
    const std::string& path,
    data::global::HashCache& cache);
}
