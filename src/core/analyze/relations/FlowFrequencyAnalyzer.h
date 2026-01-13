#pragma once

#include <string>
#include <vector>

#include "data/relations/RuntimeFlow.h"

namespace core::analyze::relations
{

struct FlowFrequencyEntry
{
    std::string function;

    // wie oft insgesamt über alle Flows gesehen (über Depth-map, also 1x pro Flow)
    int totalHits = 0;

    // in wie vielen verschiedenen Flows kommt die Funktion vor
    int flowHits = 0;

    // Depth zum Sink (0 = Sink). Über alle Flows gemittelt.
    int minDepth = 0;
    int maxDepth = 0;
    double avgDepth = 0.0;
};

class FlowFrequencyAnalyzer
{
public:
    // Liefert sortiertes Ranking (default: nach flowHits desc, dann totalHits desc, dann avgDepth asc)
    static std::vector<FlowFrequencyEntry>
    analyzeRuntimeFlows(const std::vector<data::relations::RuntimeCreationFlow>& flows);

    // Nur Helper fürs Logging
    static std::vector<FlowFrequencyEntry>
    topN(const std::vector<FlowFrequencyEntry>& entries, int n);

private:
    struct Agg
    {
        int totalHits = 0;
        int flowHits = 0;

        int minDepth = 0;
        int maxDepth = 0;
        long long sumDepth = 0;
        int depthSamples = 0;

        int lastFlowIndexSeen = -1; // damit flowHits pro flow nur einmal zählt
        bool initialized = false;
    };

    static void addSample(Agg& a, int flowIndex, int depth);
};

} // namespace core::analyze::relations
