#pragma once
#include "data/global/ProjectContext.h"

namespace core::classify
{
class ClassifyController
{
public:
    explicit ClassifyController(data::global::ProjectContext& ctx);
    void run();

    void runPhase1(); // File / physisch
    void runPhase2(); // Object / semantisch

private:
    data::global::ProjectContext& m_ctx;

    data::global::ClassifyDomain mapDomain(
        data::global::TechKind kind,
        const std::string& ext,
        data::global::FileOrigin origin) const;
};
}
