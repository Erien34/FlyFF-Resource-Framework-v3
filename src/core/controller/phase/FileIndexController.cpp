#include "FileIndexController.h"
#include "log/Log.h"

#include <filesystem>

namespace fs = std::filesystem;
using namespace data::global;

namespace core::discovery
{

FileIndexController::FileIndexController(ProjectContext& ctx)
    : m_ctx(ctx)
{
}

void FileIndexController::run()
{
    Log::info("[FileIndex] Scanning files");

    m_ctx.fileIndex.files.clear();

    auto scan = [&](const std::string& root)
    {
        if (root.empty() || !fs::exists(root))
            return;

        for (auto& it : fs::recursive_directory_iterator(root))
        {
            if (!it.is_regular_file())
                continue;

            FileEntry e;
            e.absolutePath  = it.path().string();
            e.extension     = it.path().extension().string();
            e.origin        = detectOrigin(it.path());
            e.lastWriteTime =
                fs::last_write_time(it.path()).time_since_epoch().count();

            m_ctx.fileIndex.files.push_back(std::move(e));
        }
    };

    scan(m_ctx.clientPath);
    scan(m_ctx.resourcePath);
    scan(m_ctx.sourcePath);

    m_ctx.fileIndexBuilt = true;

    Log::info(
        "[FileIndex] Files indexed: " +
        std::to_string(m_ctx.fileIndex.files.size()));
}

FileOrigin FileIndexController::detectOrigin(const fs::path& p) const
{
    const std::string s = p.string();

    if (!m_ctx.clientPath.empty() && s.starts_with(m_ctx.clientPath))
        return FileOrigin::Client;

    if (!m_ctx.resourcePath.empty() && s.starts_with(m_ctx.resourcePath))
        return FileOrigin::Resource;

    if (!m_ctx.sourcePath.empty() && s.starts_with(m_ctx.sourcePath))
        return FileOrigin::Source;

    return FileOrigin::Unknown;
}

} // namespace core
