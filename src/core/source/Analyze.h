#pragma once

#include <string>

#include "core/analyze/AnalyzeBase.h"
#include "data/global/ProjectContext.h"

namespace core::source
{

class Analyze final : public core::analyze::AnalyzeBase
{
public:
    explicit Analyze(data::global::ProjectContext& ctx);

    bool analyze(data::global::LoadedFile& file) override;

private:
    data::global::ProjectContext& m_ctx;

    static std::string extractBaseName(const std::string& path);
    void extractFunctions(data::global::LoadedFile& file);
};

} // namespace core::source
