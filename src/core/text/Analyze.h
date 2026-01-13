#pragma once

#include "core/analyze/AnalyzeBase.h"
#include "data/global/ProjectContext.h"

namespace core::text
{

class Analyze final : public core::analyze::AnalyzeBase
{
public:
    explicit Analyze(data::global::ProjectContext& ctx);

    bool analyze(data::global::LoadedFile& file) override;

private:
    data::global::ProjectContext& m_ctx;

    static bool isIgnorableLine(const std::string& line);
    static std::string normalizeLine(const std::string& line);
};

} // namespace core::text
