#pragma once

#include <filesystem>
#include "data/global/ProjectContext.h"

namespace core::discovery
{

class FileIndexController
{
public:
    explicit FileIndexController(data::global::ProjectContext& ctx);

    void run();

private:
    data::global::ProjectContext& m_ctx;

    data::global::FileOrigin detectOrigin(const std::filesystem::path& p) const;
};

} // namespace core
