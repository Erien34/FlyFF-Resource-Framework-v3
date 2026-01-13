#pragma once

#include "data/global/ProjectContext.h"

namespace core::analyze
{

class ObjectBinder
{
public:
    static void bind(data::global::ProjectContext& ctx);
};

} // namespace core::analyze