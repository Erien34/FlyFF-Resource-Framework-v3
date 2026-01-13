#pragma once

#include "data/global/ProjectContext.h"
#include "load/CompositeLoader.h"

#include <memory>

namespace core::load
{

class LoadController
{
public:
    explicit LoadController(data::global::ProjectContext& ctx);

    void run();

private:
    data::global::ProjectContext& m_ctx;
    std::unique_ptr<CompositeLoader> m_loader;
};

}
