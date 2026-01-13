#include "global/ClassifiedFile.h"
#include "helper/ContentHash.h"
#include "global/ProjectContext.h"
#include "DedupUtil.h"
#include "log/Log.h"

#include <unordered_map>

using namespace data::global;

namespace core::classify
{

void deduplicateByContent(
    std::vector<ClassifiedFile>& files,
    HashCache& hashCache)
{
    std::unordered_map<uint64_t, ClassifiedFile> unique;
    unique.reserve(files.size());

    for (auto& cf : files)
    {
        if (cf.domain == ClassifyDomain::Asset ||
            cf.domain == ClassifyDomain::Binary)
        {
            cf.contentHash =
                core::helper::hashFileCached(
                    cf.entry.absolutePath,
                    hashCache
                    );
        }

        if (cf.contentHash == 0)
        {
            unique.emplace(reinterpret_cast<uint64_t>(&cf), std::move(cf));
            continue;
        }

        auto it = unique.find(cf.contentHash);
        if (it == unique.end())
        {
            unique.emplace(cf.contentHash, std::move(cf));
            continue;
        }

        if (originPriority(cf.entry.origin) >
            originPriority(it->second.entry.origin))
        {
            it->second = std::move(cf);
        }
    }

    files.clear();
    files.reserve(unique.size());
    for (auto& [_, v] : unique)
        files.push_back(std::move(v));

    Log::info("[Dedup] Final unique files: " +
              std::to_string(files.size()));
}

}
