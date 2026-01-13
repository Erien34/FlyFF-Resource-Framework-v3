#pragma once

#include "data/global/ProjectContext.h"

namespace core::stats
{
    class ExtensionStats
    {
    public:
        static void logDiscoveryStats(const data::global::ProjectContext& ctx);
    };
}