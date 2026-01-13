#pragma once

#include "data/global/ProjectContext.h"

namespace core::discovery
{

class DiscoveryController
{
public:
    explicit DiscoveryController(data::global::ProjectContext& ctx);

    // entscheidet automatisch, welche Phase laufen darf
    void run();

    // explizite Phasen (für Debug / gezielten Aufruf)
    void runPhase1(); // File / physisch
    void runPhase2(); // FunctionMap / semantisch (Objects)

private:
    data::global::ProjectContext& m_ctx;
};

} // namespace core::discovery
