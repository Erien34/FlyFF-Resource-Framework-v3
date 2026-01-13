#include "LoadController.h"
#include "log/Log.h"

namespace core::load
{

LoadController::LoadController(data::global::ProjectContext& ctx)
    : m_ctx(ctx),
      m_loader(std::make_unique<CompositeLoader>())
{
}

void LoadController::run()
{
    if (m_ctx.classified.files.empty())
    {
        Log::info("[Load] No classified files – skipping load");
        return;
    }

    m_ctx.loaded.clear();

    for (const auto& cf : m_ctx.classified.files)
    {
        data::global::LoadedFile lf;

        // 🔑 WICHTIG: Source IMMER initialisieren
        lf.source = cf;

        if (m_loader->load(cf, lf))
        {
            m_ctx.loaded.files.push_back(std::move(lf));
        }
    }

    m_ctx.loadedBuilt = true;

    Log::info(
        "[Load] Loaded files: " +
        std::to_string(m_ctx.loaded.files.size()));
}

}
