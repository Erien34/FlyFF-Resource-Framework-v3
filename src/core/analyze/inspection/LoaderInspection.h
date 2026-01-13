#pragma once

#include "data/global/ProjectContext.h"
#include "data/analysis/LoaderSignatureMap.h"

namespace core::analysis::inspection
{

class LoaderInspection
{
public:
    explicit LoaderInspection(data::global::ProjectContext& ctx);

    data::analysis::LoaderSignatureMap build();

private:
    data::global::ProjectContext& m_ctx;

    void inspectFunction(
        const data::global::FunctionEntry& fn,
        data::analysis::LoaderSignature& sig
    );
};

} // namespace core::analysis::inspection
