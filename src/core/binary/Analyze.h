#pragma once

#include "core/analyze/AnalyzeBase.h"
#include "data/global/ProjectContext.h"
#include "data/global/BinaryInfo.h"
#include "data/global/LoadedFile.h"

namespace core::binary
{

class Analyze final : public core::analyze::AnalyzeBase
{
public:
    explicit Analyze(data::global::ProjectContext& ctx);

    bool analyze(data::global::LoadedFile& file) override;

private:
    data::global::ProjectContext& m_ctx;
};

} // namespace core::binary
