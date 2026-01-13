#pragma once

#include "data/global/ProjectContext.h"
#include "Rule.h"
#include <vector>

namespace core::rules
{
class RuleSuggestionScanner
{
public:
    explicit RuleSuggestionScanner(data::global::ProjectContext& ctx);

    void run();

private:
    data::global::ProjectContext& m_ctx;
};
}
