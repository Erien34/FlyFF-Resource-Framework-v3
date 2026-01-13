#pragma once

#include "data/global/ProjectContext.h"

namespace core::rules
{

// Applies discovery rules.json to extensions.json.
// Purpose:
// - reconstruct extensions.json after deletion
// - force techKind mapping from rules (ground truth)
// - mark entries as auto when covered by a rule
class ApplyRulesToExtensions
{
public:
    explicit ApplyRulesToExtensions(data::global::ProjectContext& ctx)
        : m_ctx(ctx) {}

    void run();

private:
    data::global::ProjectContext& m_ctx;
};

} // namespace core::rules
