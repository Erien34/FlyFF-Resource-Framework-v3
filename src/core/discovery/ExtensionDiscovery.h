#pragma once

#include "data/global/ProjectContext.h"

namespace core::discovery
{

class ExtensionDiscovery
{
public:
    explicit ExtensionDiscovery(data::global::ProjectContext& ctx);

    void run();

private:
    data::global::ProjectContext& m_ctx;
};

} // namespace core::discovery
