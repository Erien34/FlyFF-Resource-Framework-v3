#pragma once
#include "global/ProjectContext.h"


namespace core::rules
{
class RuleAutoStatusApplier
{
public:
    explicit RuleAutoStatusApplier(data::global::ProjectContext& ctx);
    void run();

private:
    data::global::ProjectContext& m_ctx;
};
}
