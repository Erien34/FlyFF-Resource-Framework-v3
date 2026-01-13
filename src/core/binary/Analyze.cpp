#include "Analyze.h"

namespace core::binary
{

Analyze::Analyze(data::global::ProjectContext& ctx)
    : m_ctx(ctx)
{
}

bool Analyze::analyze(data::global::LoadedFile& file)
{
    if (file.source.domain != data::global::ClassifyDomain::Binary)
        return false;

    data::global::BinaryInfo info;
    info.path      = file.source.entry.absolutePath;
    info.extension = file.source.entry.extension;
    info.size      = static_cast<std::uint64_t>(file.rawData.size());

    m_ctx.binaries.push_back(std::move(info));
    return true;
}

} // namespace core::binary
