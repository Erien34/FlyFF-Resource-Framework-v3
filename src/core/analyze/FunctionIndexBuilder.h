#pragma once

#include "data/global/ProjectContext.h"

namespace core::analyze
{

class FunctionIndexBuilder
{
public:
    explicit FunctionIndexBuilder(data::global::ProjectContext& ctx);

    void run();

private:
    data::global::ProjectContext& m_ctx;

    std::string canonicalize(const std::string& rawName) const;
};

} // namespace core::analyze
