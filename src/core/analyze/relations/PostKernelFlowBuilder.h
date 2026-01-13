#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include "data/global/FunctionIndexStore.h"
#include "data/relations/CallGraph.h"
#include "data/relations/PostKernelFlow.h"
#include "data/relations/RuntimeFlow.h" // RuntimeObjectKind

namespace core::analyze::relations
{

struct PostKernelFlowConfig
{
    int maxDepth = 10;
    int maxNodes = 2000;

    bool stopAtLoaderBoundary = false;
    bool useRelevanceFilter = true;

    std::vector<std::string> seedFields;
    std::vector<std::string> seedEvidence;

    // erlaubt raw->canonical über aliasMap
    bool allowAliasFallback = true;
};

class PostKernelFlowBuilder
{
public:
    PostKernelFlowBuilder(
        const data::global::FunctionIndexStore& index,
        const data::relations::CallGraph& graph
        );

    std::vector<data::relations::PostKernelFlow> build(
        data::relations::RuntimeObjectKind kind,
        const std::vector<std::string>& startFunctions,
        const PostKernelFlowConfig& cfg
        );

private:
    const data::global::FunctionIndexStore& m_index;
    const data::relations::CallGraph& m_graph;

    // raw/canonical -> canonical
    std::string canon(const std::string& maybeRawOrCanon, bool allowAliasFallback) const;

    static std::string shortName(const std::string& fn);
    static bool isLoaderBoundary(const std::string& fn);
    std::string rawForCanonical(const std::string& canonical) const;

    data::relations::PostKernelRole detectRole(
        const std::string& functionCanon,
        const PostKernelFlowConfig& cfg,
        std::vector<std::string>& outEvidence) const;

    bool isRelevantFunction(
        const std::string& functionCanon,
        const PostKernelFlowConfig& cfg) const;

    // source helpers
    static std::string toString(const data::global::LoadedFile& f);
    static std::string extractBodyForFunction(const std::string& content, const std::string& functionName);
};

} // namespace core::analyze::relations
