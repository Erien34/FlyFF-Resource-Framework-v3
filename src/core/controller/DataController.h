#pragma once

#include <string>

#include "config/ConfigManager.h"
#include "project/ProjectData.h"
#include "data/global/ProjectContext.h"

#include "core/controller/phase/FileIndexController.h"
#include "core/controller/phase/DiscoveryController.h"
#include "core/controller/phase/ClassifyController.h"
#include "core/controller/phase/LoadController.h"
#include "core/controller/phase/AnalyzeController.h"

namespace core
{

class DataController
{
public:
    DataController();
    ~DataController();

    bool initialize(const std::string& projectRoot,
                    data::global::ProjectContext& context);

    void update();

    void applyFirstRunConfig(
        const std::string& clientPath,
        const std::string& resourcePath,
        const std::string& sourcePath
        );

    void buildFileIndex();

    const ProjectData& projectData() const { return m_projectData; }
    const data::global::ProjectContext& context() const { return *m_context; }

private:
    void stepInitializing();
    void bootstrapProjectFolders();

private:
    std::string m_projectRoot;

    ProjectData m_projectData;
    data::global::ProjectContext* m_context = nullptr;

    ConfigManager* m_config = nullptr;

    discovery::FileIndexController* m_fileIndexController = nullptr;
    discovery::DiscoveryController* m_discoveryController = nullptr;
    classify::ClassifyController* m_classifyController = nullptr;
    core::load::LoadController* m_loadController = nullptr;
    core::analyze::AnalyzeController* m_analyzeController = nullptr;
};

} // namespace core
