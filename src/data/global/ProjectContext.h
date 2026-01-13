#pragma once

#include <string>
#include "data/global/FileIndexStore.h"
#include "data/global/DiscoveryStore.h"
#include "data/global/ClassifyStore.h"
#include "data/global/HashCache.h"
#include "data/global/LoadStore.h"
#include "data/global/SourceUnit.h"
#include "data/global/FunctionMap.h"
#include "data/global/TextStore.h"
#include "data/global/BinaryInfo.h"
#include "data/global/AssetInfo.h"
#include "data/global/RelationStore.h"
#include "data/object/ObjectFactsStore.h"
#include "object/BoundRuntimeObject.h"
#include "object/ObjectClassification.h"
#include "data/global/FunctionIndexStore.h"
#include "data/analyze/AnalyzeStore.h"

namespace data::global
{
struct ProjectContext
{
    // ---------------------------
    // Paths
    // ---------------------------
    std::string projectRoot;
    std::string clientPath;
    std::string resourcePath;
    std::string sourcePath;

    std::string playerManifestPath;

    // ---------------------------
    // State flags (NO DataState!)
    // ---------------------------
    bool firstRunRequired = false;
    bool configLoaded     = false;
    bool initialized      = false;

    // ---------------------------
    // Phase completion flags
    // ---------------------------
    bool fileIndexBuilt       = false;

    bool classifiedPhase1 = false;
    bool classifiedPhase2 = false;
    bool loadedBuilt = false;
    bool analyzed = false;

    bool sourceAnalyzed = false;
    bool textAnalyzed = false;
    bool binaryAnalyzed = false;
    bool assetAnalyzed  = false;

    bool schematicDomainsDiscovered = false;
    bool extensionsDiscovered = false;

    bool discoveryPhase1Completed = false;
    bool discoveryPhase2Completed = false;
    bool objectFactsBuilt = false;
    bool functionMapBuilt         = false;
    bool functionIndexBuilt = false;

    bool manifestLoaded = false;

    std::vector<BinaryInfo> binaries;
    std::vector<AssetInfo>  assets;

    // ---------------------------
    // Shared data containers
    // ---------------------------
    FileIndexStore fileIndex;
    DiscoveryStore discovery;
    ClassifyStore  classified;
    LoadStore      loaded;
    TextStore text;
    RelationStore relations;
    data::object::ObjectFactsStore objectFacts;
    data::analyze::AnalyzeStore analyze;

    FunctionIndexStore functionIndex;

    std::unordered_map<
        std::string,
        data::object::BoundRuntimeObject
        > boundRuntimeObjects;

    std::unordered_map<
        data::relations::RuntimeObjectKind,
        data::analyze::RuntimeAnalyzeResult
        > runtimeAnalyzeResults;

    std::unordered_map<std::string, data::object::ObjectClassification>
        objectClassification;
    bool objectClassificationCompleted = false;

    std::unordered_map<std::string, data::global::SourceUnit> sourceUnits;
    data::global::FunctionMap functionMap;

    // ---------------------------
    // Helpers
    // ---------------------------
    HashCache hashCache;
    bool hasValidPaths() const
    {
        return !clientPath.empty()
        && !resourcePath.empty()
            && !sourcePath.empty();
    }
};

} // namespace data::global
