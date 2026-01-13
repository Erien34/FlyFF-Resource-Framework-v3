#pragma once

#include "data/global/ProjectContext.h"
#include "data/discovery/ObjectDiscoveryReport.h"

namespace core::discovery
{

class ObjectFinder
{
public:
    explicit ObjectFinder(data::global::ProjectContext& ctx);

    void run();

private:
    data::global::ProjectContext& m_ctx;

    void scanFunctionIndex(
        const data::global::FunctionIndexStore& index,
        data::discovery::ObjectDiscoveryReport& report);

    static std::string extractObjectName(const std::string& functionName);
};

} // namespace core::discovery::object
