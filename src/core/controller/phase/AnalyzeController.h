#pragma once

#include "data/global/ProjectContext.h"
#include "core/manifest/ManifestLoader.h"
#include "data/manifest/PlayerManifest.h"

namespace core::analyze
{

class AnalyzeController
{
public:
    explicit AnalyzeController(data::global::ProjectContext& ctx);

    void run();

private:
    data::global::ProjectContext& m_ctx;
    core::manifest::PlayerManifest m_playerManifest;
};

}
