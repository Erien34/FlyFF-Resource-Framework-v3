#include "FlowReducer.h"

#include <unordered_map>

using namespace core::analyze::relations;
using namespace data::relations;

// ---------------- Public API ----------------

std::vector<RuntimeCreationFlow>
FlowReducer::reduce(const std::vector<RuntimeCreationFlow>& flows)
{
    std::vector<RuntimeCreationFlow> out;
    out.reserve(flows.size());

    for (const auto& flow : flows)
    {
        RuntimeCreationFlow nf;
        nf.objectKind   = flow.objectKind;     // ✅ Enum bleibt Enum
        nf.sinkFunction = flow.sinkFunction;

        // simple normalize: collapse consecutive duplicates
        std::string last;
        for (const auto& n : flow.chain)
        {
            if (n.function == last) continue;
            last = n.function;
            nf.chain.push_back(n);
        }

        out.push_back(std::move(nf));
    }

    return out;
}

// ---------------- Normalization ----------------

std::string FlowReducer::normalizeFunction(const std::string& fn)
{
    const std::string s = shortName(fn);

    // --- Core Item Creation ---
    if (contains(s, "CreateItem"))
        return "ItemCreationCore";

    // --- Quest ---
    if (contains(s, "Quest"))
        return "QuestFlow";

    // --- Script ---
    if (contains(s, "Script"))
        return "ScriptFlow";

    // --- NPC / Shop / Exchange ---
    if (contains(s, "Npc") ||
        contains(s, "Shop") ||
        contains(s, "Exchange") ||
        contains(s, "Mix") ||
        contains(s, "Transform"))
        return "NpcExchangeFlow";

    // --- Admin / GM ---
    if (contains(s, "Admin") ||
        contains(s, "GM"))
        return "AdminFlow";

    // --- Loader / Data ---
    if (contains(s, "Load") ||
        contains(s, "Read"))
        return "DataLoader";

    // --- Noise / ignore ---
    if (contains(s, "while") ||
        contains(s, "switch") ||
        contains(s, "ERR_"))
        return "";

    return "Other";
}

std::string FlowReducer::detectCreationKind(const std::string& fn)
{
    const std::string s = shortName(fn);

    if (contains(s, "Quest"))
        return "Quest";
    if (contains(s, "Script"))
        return "Script";
    if (contains(s, "Admin") || contains(s, "GM"))
        return "Admin";
    if (contains(s, "Shop") || contains(s, "Exchange") || contains(s, "Mix"))
        return "Exchange";

    return "System";
}

// ---------------- Utilities ----------------

std::string FlowReducer::shortName(const std::string& fn)
{
    const auto p = fn.rfind("::");
    if (p == std::string::npos)
        return fn;
    return fn.substr(p + 2);
}

bool FlowReducer::contains(const std::string& s, const std::string& needle)
{
    return s.find(needle) != std::string::npos;
}
