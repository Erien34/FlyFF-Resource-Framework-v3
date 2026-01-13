#include "FlowFrequencyAnalyzer.h"

#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <algorithm>
#include <limits>

using namespace core::analyze::relations;

static std::unordered_map<std::string, int>
computeDepthsForFlow(const data::relations::RuntimeCreationFlow& flow)
{
    // Graph edges: fn -> callers (reverse call edges)
    std::unordered_map<std::string, std::vector<std::string>> edges;
    edges.reserve(flow.chain.size() * 2);

    // Sammle edges aus chain
    for (const auto& node : flow.chain)
    {
        auto& vec = edges[node.function];
        for (const auto& c : node.callers)
            vec.push_back(c);
    }

    // BFS/Relaxation: start sink at depth 0, propagate to callers as depth+1
    std::unordered_map<std::string, int> depth;
    depth.reserve(edges.size() + 8);

    std::queue<std::string> q;
    depth[flow.sinkFunction] = 0;
    q.push(flow.sinkFunction);

    while (!q.empty())
    {
        auto cur = q.front();
        q.pop();

        const int curD = depth[cur];

        auto it = edges.find(cur);
        if (it == edges.end())
            continue;

        for (const auto& caller : it->second)
        {
            const int cand = curD + 1;

            auto dit = depth.find(caller);
            if (dit == depth.end() || cand < dit->second)
            {
                depth[caller] = cand;
                q.push(caller);
            }
        }
    }

    // Auch wenn sink nicht in chain vorkommt, depth enthält ihn.
    return depth;
}

void FlowFrequencyAnalyzer::addSample(Agg& a, int flowIndex, int depth)
{
    a.totalHits++;

    if (a.lastFlowIndexSeen != flowIndex)
    {
        a.flowHits++;
        a.lastFlowIndexSeen = flowIndex;
    }

    if (!a.initialized)
    {
        a.initialized = true;
        a.minDepth = depth;
        a.maxDepth = depth;
    }
    else
    {
        a.minDepth = std::min(a.minDepth, depth);
        a.maxDepth = std::max(a.maxDepth, depth);
    }

    a.sumDepth += depth;
    a.depthSamples++;
}

std::vector<FlowFrequencyEntry>
FlowFrequencyAnalyzer::analyzeRuntimeFlows(const std::vector<data::relations::RuntimeCreationFlow>& flows)
{
    std::unordered_map<std::string, Agg> agg;
    agg.reserve(8192);

    for (int i = 0; i < static_cast<int>(flows.size()); ++i)
    {
        const auto& flow = flows[i];

        // Pro flow eine Depth-Map (funktion -> minDepth zum Sink)
        auto depth = computeDepthsForFlow(flow);

        // Jetzt zählt jede Funktion genau 1x pro Flow (über Depth-Map),
        // damit "flowHits" und "totalHits" sauber interpretierbar bleiben.
        for (const auto& [fn, d] : depth)
        {
            auto& a = agg[fn];
            addSample(a, i, d);
        }
    }

    std::vector<FlowFrequencyEntry> out;
    out.reserve(agg.size());

    for (auto& [fn, a] : agg)
    {
        FlowFrequencyEntry e;
        e.function  = fn;
        e.totalHits = a.totalHits;
        e.flowHits  = a.flowHits;
        e.minDepth  = a.minDepth;
        e.maxDepth  = a.maxDepth;
        e.avgDepth  = (a.depthSamples > 0)
            ? (static_cast<double>(a.sumDepth) / static_cast<double>(a.depthSamples))
            : 0.0;

        out.push_back(std::move(e));
    }

    // Sort: wichtigste = in vielen Flows, dann häufig, dann näher am Sink
    std::sort(out.begin(), out.end(),
        [](const FlowFrequencyEntry& A, const FlowFrequencyEntry& B)
        {
            if (A.flowHits != B.flowHits)   return A.flowHits > B.flowHits;
            if (A.totalHits != B.totalHits) return A.totalHits > B.totalHits;
            return A.avgDepth < B.avgDepth;
        });

    return out;
}

std::vector<FlowFrequencyEntry>
FlowFrequencyAnalyzer::topN(const std::vector<FlowFrequencyEntry>& entries, int n)
{
    if (n <= 0) return {};
    if (static_cast<size_t>(n) >= entries.size()) return entries;

    return std::vector<FlowFrequencyEntry>(entries.begin(), entries.begin() + n);
}
