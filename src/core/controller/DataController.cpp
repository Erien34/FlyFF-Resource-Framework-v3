#include "DataController.h"
#include "log/Log.h"
#include "core/bootstrap/Bootstrap.h"

namespace core
{
using namespace data::global;

DataController::DataController() = default;

DataController::~DataController()
{
    delete m_config;
    delete m_fileIndexController;
    delete m_discoveryController;
    delete m_classifyController;
    delete m_analyzeController;
}

bool DataController::initialize(const std::string& projectRoot,
                                ProjectContext& context)
{
    Log::info("[DataController] initialize");

    m_projectRoot = projectRoot;
    m_context = &context;
    m_context->projectRoot = projectRoot;
    m_projectData.dataPath         = m_projectRoot + "/data";

    stepInitializing();

    // Controller erst NACH Context-Erstellung
    if (!m_fileIndexController)
        m_fileIndexController = new discovery::FileIndexController(*m_context);

    if (!m_discoveryController)
        m_discoveryController = new discovery::DiscoveryController(*m_context);

    if (!m_classifyController)
        m_classifyController = new classify::ClassifyController(*m_context);

    if (!m_loadController)
        m_loadController = new core::load::LoadController(*m_context);

    if (!m_analyzeController)
        m_analyzeController = new core::analyze::AnalyzeController(*m_context);

    return true;
}

void DataController::applyFirstRunConfig(
    const std::string& clientPath,
    const std::string& resourcePath,
    const std::string& sourcePath)
{
    if (!m_config)
        return;

    Log::info("Applying FirstRun configuration");

    m_config->setClientPath(clientPath);
    m_config->setResourcePath(resourcePath);
    m_config->setSourcePath(sourcePath);
    m_config->save();

    m_context->clientPath   = clientPath;
    m_context->resourcePath = resourcePath;
    m_context->sourcePath   = sourcePath;
    m_context->firstRunRequired = false;

    stepInitializing();
}

void DataController::stepInitializing()
{
    Log::info("Step: Initializing");

    // ---- Sync ProjectData root first ----
    m_projectData.projectRoot = m_projectRoot;

    // ---- Derive internal project folders (MUST exist before Bootstrap) ----
    m_projectData.configPath       = m_projectRoot + "/config";
    m_projectData.logPath          = m_projectRoot + "/log";
    m_projectData.dataPath         = m_projectRoot + "/data";
    m_projectData.internalDataPath = m_projectData.dataPath + "/internal";
    m_projectData.manifestPath = m_projectData.internalDataPath + "/manifest";
    m_projectData.externalDataPath = m_projectData.dataPath + "/external";
    m_projectData.assetCachePath   = m_projectRoot + "/assets";
    m_projectData.pluginPath       = m_projectRoot + "/plugins";

    //Manifest
    m_projectData.playerManifestJsonPath = m_projectData.manifestPath + "/playermanifest.json";

    // ---- Classify folder (V3) ----
    m_projectData.classifyPath          = m_projectData.internalDataPath + "/classify";
    m_projectData.extensionsJsonPath    = m_projectData.classifyPath + "/extensions.json";
    m_projectData.domainsJsonPath       = m_projectData.classifyPath + "/domains.json";
    m_projectData.schematicDomainsJsonPath =  m_projectData.classifyPath + "/schematic_domains.json";
    m_projectData.rulesJsonPath         = m_projectData.classifyPath + "/rules.json";

    // ✅ Bootstrap now safe
    core::bootstrap::Bootstrap::run(m_projectData);

    // ---- Load config AFTER bootstrap (so config folder exists) ----
    if (!m_config)
        m_config = new ConfigManager(m_projectRoot);

    if (!m_config->load())
    {
        Log::info("Config missing -> FirstRun required");
        m_context->firstRunRequired = true;
        return;
    }

    m_context->clientPath   = m_config->clientPath();
    m_context->resourcePath = m_config->resourcePath();
    m_context->sourcePath   = m_config->sourcePath();
    m_context->playerManifestPath = m_projectData.playerManifestJsonPath;


    if (!m_context->hasValidPaths())
    {
        Log::info("Invalid config -> FirstRun required");
        m_context->firstRunRequired = true;
        return;
    }

    m_context->initialized  = true;
    m_context->configLoaded = true;

    Log::info("Project initialization completed");
}

void DataController::buildFileIndex()
{
    if (!m_fileIndexController)
        return;

    Log::info("[DataController] buildFileIndex");
    m_fileIndexController->run();
    m_context->fileIndexBuilt = true;
}

void DataController::update()
{
    if (!m_context || !m_context->initialized)
        return;

    // 1) File Index
    if (!m_context->fileIndexBuilt)
    {
        m_fileIndexController->run();
        return;
    }

    // 2) Discovery Phase 1 (physisch)
    if (!m_context->discoveryPhase1Completed)
    {
        m_discoveryController->runPhase1();
        return;
    }

    // 3) Classify (file-level, domains, dedup)
    if (!m_context->classifiedPhase1)
    {
        m_classifyController->runPhase1();
        return;
    }

    // 4) Load
    if (!m_context->loadedBuilt)
    {
        m_loadController->run();
        return;
    }

    // 5) Analyze (FunctionMap, CallGraph, Kernel, etc.)
    if (!m_context->analyzed)
    {
        m_analyzeController->run();
        return;
    }

    // 6) Discovery Phase 2 (Object discovery)
    if (m_context->functionMapBuilt &&
        !m_context->discoveryPhase2Completed)
    {
        m_discoveryController->runPhase2();
        return;
    }

    // 7) Object Classification / Decisions (NEXT)
    if (m_context->discoveryPhase2Completed &&
        !m_context->objectClassificationCompleted)
    {
        m_classifyController->runPhase2();
        return;
    }

    // 8) Normalize / Context / Refactor
}

} // namespace core
