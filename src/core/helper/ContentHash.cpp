#include "helper/ContentHash.h"
#include "log/Log.h"

#include <fstream>
#include <vector>
#include <filesystem>

#define XXH_INLINE_ALL
#include "xxhash.h"

namespace core::helper
{

uint64_t hashFileContent(const std::string& path)
{
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open())
    {
        core::Log::error("[Hash] Failed to open: " + path);
        return 0;
    }

    std::vector<char> buffer(64 * 1024);
    XXH64_state_t* state = XXH64_createState();
    XXH64_reset(state, 0);

    while (in)
    {
        in.read(buffer.data(), buffer.size());
        std::streamsize read = in.gcount();
        if (read > 0)
            XXH64_update(state, buffer.data(), static_cast<size_t>(read));
    }

    uint64_t hash = XXH64_digest(state);
    XXH64_freeState(state);
    return hash;
}

uint64_t hashFileCached(
    const std::string& path,
    data::global::HashCache& cache)
{
    namespace fs = std::filesystem;

    const uint64_t size  = fs::file_size(path);
    const uint64_t mtime =
        fs::last_write_time(path).time_since_epoch().count();

    auto& entry = cache.byPath[path];

    if (entry.hash != 0 &&
        entry.size == size &&
        entry.mtime == mtime)
    {
        return entry.hash;
    }

    const uint64_t h = hashFileContent(path);

    entry.hash  = h;
    entry.size  = size;
    entry.mtime = mtime;

    return h;
}

} // namespace core::helper
