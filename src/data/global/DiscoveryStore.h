#pragma once
#include <unordered_map>
#include <string>
#include "global/FileIndexStore.h"
#include "data/discovery/SchematicClassification.h"
#include "data/discovery/ObjectDiscoveryReport.h"

namespace data::global
{
struct DiscoveryStore
{
    std::unordered_map<std::string, TechKind> extensionKinds;
    std::unordered_map<uint64_t, data::discovery::SchematicClassification> schematicDomains;

    // PATH-basierter Index
    std::unordered_map<std::string, discovery::SchematicClassification> schematicDomainsByPath;

    // ACTIVE (dedup, produktiv)
    std::unordered_map<std::string, discovery::SchematicClassification> activeSchematicDomains;

    discovery::ObjectDiscoveryReport objectReport;
};
}
