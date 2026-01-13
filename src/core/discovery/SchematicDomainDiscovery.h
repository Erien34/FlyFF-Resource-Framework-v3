#pragma once

#include "data/global/ProjectContext.h"

namespace core::discovery
{

class SchematicDomainDiscovery
{
public:
    explicit SchematicDomainDiscovery(data::global::ProjectContext& ctx);
    void run();

private:
    data::global::ProjectContext& m_ctx;
};

} // namespace core::discovery
