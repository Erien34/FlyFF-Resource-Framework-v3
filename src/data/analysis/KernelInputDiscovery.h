#pragma once

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>

#include "data/analysis/CreationPhase.h"

namespace data::analysis
{

// Statistiken pro Feld (exhaustive discovery)
struct KernelFieldStats
{
    int flowsSeen = 0;   // in wie vielen Flows kommt das Feld vor (pre-initialize)
    int totalHits = 0;   // wie oft insgesamt (über alle Flows)

    std::unordered_map<CreationPhase, int> phaseHits; // Input/Interpret/Validate
};

// Ergebnis-Report
struct KernelInputDiscoveryReport
{
    int totalFlows = 0;

    // canonicalField -> stats
    std::unordered_map<std::string, KernelFieldStats> fields;

    // convenience
    std::unordered_set<std::string> required;
    std::unordered_set<std::string> optional;
    std::unordered_set<std::string> allFields;
    std::unordered_set<std::string> lifecycle;
};

// kleine Helfer zum Sortieren/Logging
struct KernelFieldRank
{
    std::string field;
    int flowsSeen = 0;
    int totalHits = 0;
    double coverage = 0.0;
};

inline std::vector<KernelFieldRank> rankByCoverage(
    const KernelInputDiscoveryReport& r
)
{
    std::vector<KernelFieldRank> out;
    out.reserve(r.fields.size());

    for (const auto& [field, st] : r.fields)
    {
        KernelFieldRank e;
        e.field = field;
        e.flowsSeen = st.flowsSeen;
        e.totalHits = st.totalHits;
        e.coverage = (r.totalFlows > 0)
            ? (double)st.flowsSeen / (double)r.totalFlows
            : 0.0;

        out.push_back(std::move(e));
    }

    std::sort(out.begin(), out.end(),
        [](const KernelFieldRank& a, const KernelFieldRank& b)
        {
            if (a.coverage != b.coverage) return a.coverage > b.coverage;
            return a.totalHits > b.totalHits;
        });

    return out;
}

} // namespace data::analysis
