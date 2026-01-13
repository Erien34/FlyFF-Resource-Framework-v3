#include "DiscoveryController.h"
#include "log/Log.h"

#include "core/discovery/ExtensionDiscovery.h"
#include "discovery/SchematicDomainDiscovery.h"
#include "core/discovery/object/ObjectFinder.h"
#include "core/analyze/ObjectBinder.h"

namespace core::discovery
{

DiscoveryController::DiscoveryController(data::global::ProjectContext& ctx)
    : m_ctx(ctx)
{
}

void DiscoveryController::run()
{
    // Phase 1: physisch
    if (!m_ctx.discoveryPhase1Completed)
    {
        runPhase1();
        return;
    }

    // Phase 2: semantisch (erst NACH Analyze!)
    if (m_ctx.functionMapBuilt && !m_ctx.discoveryPhase2Completed)
    {
        runPhase2();
        return;
    }
}

void DiscoveryController::runPhase1()
{
    if (!m_ctx.fileIndexBuilt)
    {
        Log::info("[Discovery] Phase 1 waiting for FileIndex");
        return;
    }

    Log::info("[Discovery] Phase 1 - physical discovery");

    {
        ExtensionDiscovery ext(m_ctx);
        ext.run();
    }

    {
        SchematicDomainDiscovery sch(m_ctx);
        sch.run();
        m_ctx.schematicDomainsDiscovered = true;
    }

    m_ctx.discoveryPhase1Completed = true;
    Log::info("[Discovery] Phase 1 completed");
}

void DiscoveryController::runPhase2()
{
    if (!m_ctx.functionMapBuilt || !m_ctx.analyzed)
    {
        Log::info("[Discovery] Phase 2 waiting for Analyze");
        return;
    }

    Log::info("[Discovery] Phase 2 - object discovery");

    {
        core::discovery::ObjectFinder finder(m_ctx);
        finder.run();
    }

    core::analyze::ObjectBinder::bind(m_ctx);

    m_ctx.discoveryPhase2Completed = true;
    Log::info("[Discovery] Phase 2 completed");
}

} // namespace core::discovery
