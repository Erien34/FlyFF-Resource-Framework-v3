#pragma once

#include <vector>
#include <string>
#include <unordered_set>

#include "data/global/FunctionIndexStore.h"
#include "data/relations/RuntimeFlow.h"
#include "data/relations/CallGraph.h"

namespace core::analyze::relations
{

struct RuntimeBacktraceConfig
{
    int maxDepth = 8;
    int maxNodes = 2000;
    int maxCallersPerNode = 30;
};

class RuntimeBacktraceBuilder
{
public:
    RuntimeBacktraceBuilder(
        const data::global::FunctionIndexStore& index,
        const data::relations::CallGraph& graph);

    std::vector<data::relations::RuntimeCreationFlow>
    buildRuntimeFlows(
        data::relations::RuntimeObjectKind kind,
        const RuntimeBacktraceConfig& cfg = {});

private:
    const data::global::FunctionIndexStore& m_index;
    const data::relations::CallGraph& m_graph;

    // --- sink detection ---
    bool isRuntimeCreationSink(
        data::relations::RuntimeObjectKind kind,
        const std::string& canonicalFn) const;

    // --- backtrace ---
    void traceBack(
        const std::string& fn,
        std::vector<data::relations::RuntimeBacktraceNode>& out,
        int depth,
        std::unordered_set<std::string>& visited,
        int& budget,
        const RuntimeBacktraceConfig& cfg) const;

    static bool isLoaderBoundary(const std::string& fn);

    // helpers
    static std::string shortName(const std::string& fn);
};

} // namespace core::analyze::relations
