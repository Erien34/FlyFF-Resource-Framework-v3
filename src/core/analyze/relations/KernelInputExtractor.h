// KernelInputExtractor.h
#pragma once

#include <string>
#include <unordered_set>
#include <vector>

#include "data/analysis/KernelInputDiscovery.h"
#include "data/analysis/CreationPhase.h"
#include "data/relations/RuntimeFlow.h"          // RuntimeCreationFlow / chain nodes
#include "data/global/FunctionIndexStore.h"      // ✅ canonical index

namespace core::analyze::relations
{

struct KernelInputExtractorConfig
{
    // Required wenn coverage >= requiredCoverage (1.0 = in allen Flows)
    double requiredCoverage = 1.0;

    // Stoppt Analyse NACH Initialize (wenn includeInitializeEvidence=true),
    // sonst VOR Initialize.
    bool stopAtInitialize = true;

    // Initialize-Knoten als Evidence mitnehmen
    bool includeInitializeEvidence = true;

    // Integrate ignorieren
    bool ignoreIntegrate = true;

    // Parameterstrings aus FunctionIndexStore einbeziehen (wenn verfügbar)
    bool useSignatureParameters = true;

    // minimaler Token-Len (nur für parameter-token fallback)
    int minTokenLen = 3;

    // Debug: wenn true, wird versucht raw->canonical via aliasMap zu mappen
    bool allowAliasFallback = true;
};

class KernelInputExtractor
{
public:
    static data::analysis::KernelInputDiscoveryReport discoverKernelInputs(
        data::relations::RuntimeObjectKind kind,
        const std::vector<data::relations::RuntimeCreationFlow>& flows,
        const data::global::FunctionIndexStore& index,
        const KernelInputExtractorConfig& cfg = {}
        );

private:
    // --- canonical resolution ---
    static std::string resolveCanonicalName(
        const std::string& maybeRawOrCanonical,
        const data::global::FunctionIndexStore& index,
        bool allowAliasFallback
        );

    // --- phase classifier (string-based, expects canonicalName) ---
    static data::analysis::CreationPhase classifyPhase(const std::string& canonicalFnName);

    // --- semantic evidence extraction ---
    static void addStructuralEvidence(
        data::relations::RuntimeObjectKind kind,
        const std::string& canonicalFnName,
        std::unordered_set<std::string>& outFields
        );

    static void addSemanticEvidence(
        data::relations::RuntimeObjectKind kind,
        const std::string& canonicalFnName,
        data::analysis::CreationPhase phase,
        std::unordered_set<std::string>& outFields
        );

    static void addParameterEvidence(
        const data::global::FunctionEntry* entry,
        std::unordered_set<std::string>& outFields,
        int minTokenLen
        );

    // --- token helpers ---
    static void tokenize(const std::string& s, std::vector<std::string>& out, int minLen);
    static std::string toLower(std::string s);

    static bool containsAny(const std::string& s, std::initializer_list<const char*> keys);
    static bool startsWith(const std::string& s, const char* prefix);
};

} // namespace core::analyze::relations
