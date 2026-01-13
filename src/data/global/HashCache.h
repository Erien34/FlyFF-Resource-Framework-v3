#pragma once
#include <unordered_map>
#include <string>
#include <cstdint>

namespace data::global
{
struct HashCacheEntry
{
    uint64_t hash  = 0;
    uint64_t size  = 0;
    uint64_t mtime = 0;
};

struct HashCache
{
    std::unordered_map<std::string, HashCacheEntry> byPath;
};
}