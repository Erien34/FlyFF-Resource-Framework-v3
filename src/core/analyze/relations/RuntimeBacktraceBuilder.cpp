#include "RuntimeBacktraceBuilder.h"

#include <algorithm>
#include <cctype>

using namespace core::analyze::relations;
using namespace data::relations;
using namespace data::global;

// ------------------------------------------------------------
// helpers
// ------------------------------------------------------------

static std::string toLower(std::string s)
{
    for (char& c : s)
        c = (char)std::tolower((unsigned char)c);
    return s;
}

std::string RuntimeBacktraceBuilder::shortName(const std::string& fn)
{
    const auto p = fn.rfind("::");
    if (p == std::string::npos)
        return fn;
    return fn.substr(p + 2);
}

static bool containsBoth(const std::string& s,
                         const char* a,
                         const char* b)
{
    return s.find(a) != std::string::npos &&
           s.find(b) != std::string::npos;
}

static bool containsAny(const std::string& s,
                        std::initializer_list<const char*> keys)
{
    for (auto* k : keys)
        if (s.find(k) != std::string::npos)
            return true;
    return false;
}

// ------------------------------------------------------------

RuntimeBacktraceBuilder::RuntimeBacktraceBuilder(
    const FunctionIndexStore& index,
    const CallGraph& graph)
    : m_index(index), m_graph(graph)
{}

// ------------------------------------------------------------
// Loader boundary
// ------------------------------------------------------------

bool RuntimeBacktraceBuilder::isLoaderBoundary(const std::string& fn)
{
    const std::string s = toLower(shortName(fn));

    static const std::vector<std::string> prefixes = {
        "load", "read", "loadtxt", "loaddefine", "loadscript"
    };

    for (const auto& p : prefixes)
        if (s.rfind(p, 0) == 0)
            return true;

    return false;
}

// ------------------------------------------------------------
// Sink detection (canonical-safe)
// ------------------------------------------------------------

bool RuntimeBacktraceBuilder::isRuntimeCreationSink(
    RuntimeObjectKind kind,
    const std::string& canonicalFn) const
{
    const std::string full = toLower(canonicalFn);
    const std::string s    = toLower(shortName(canonicalFn));

    switch (kind)
    {
    case RuntimeObjectKind::Player:
        if (containsBoth(s,"create","player")) return true;
        if (containsBoth(s,"init","player"))   return true;
        if (containsBoth(s,"spawn","player"))  return true;
        if (containsBoth(s,"load","player"))   return true;
        if (containsBoth(s,"create","user"))   return true;
        if (containsBoth(s,"create","char"))   return true;
        if (containsAny(s,{"enterworld","startworld"})) return true;
        return false;

    case RuntimeObjectKind::Account:
        if (containsAny(s,{"login","auth","authenticate","verify"})) return true;
        if (containsBoth(s,"load","account")) return true;
        if (containsAny(s,{"selectcharacter","listcharacters"})) return true;
        return false;

    case RuntimeObjectKind::Inventory:
        if (containsBoth(s,"create","invent")) return true;
        if (containsBoth(s,"init","invent"))   return true;
        if (containsBoth(s,"load","invent"))   return true;
        if (containsBoth(s,"build","invent"))  return true;
        return false;

    case RuntimeObjectKind::Party:
        if (containsBoth(s,"create","party")) return true;
        if (containsBoth(s,"init","party"))   return true;
        if (containsBoth(s,"build","party"))  return true;
        if (containsBoth(s,"join","party"))   return true;
        return false;

    case RuntimeObjectKind::Guild:
        if (containsBoth(s,"create","guild")) return true;
        if (containsBoth(s,"init","guild"))   return true;
        if (containsBoth(s,"load","guild"))   return true;
        if (containsBoth(s,"build","guild"))  return true;
        if (containsAny(s,{"joinguild","leaveguild"})) return true;
        return false;

    case RuntimeObjectKind::Mail:
        if (containsBoth(s,"send","mail"))   return true;
        if (containsBoth(s,"create","mail")) return true;
        if (containsBoth(s,"load","mail"))   return true;
        return false;

    case RuntimeObjectKind::QuestState:
        if (containsAny(s,{"quest"}) &&
            containsAny(s,{"create","init","load","set","update","complete"}))
            return true;
        return false;

    case RuntimeObjectKind::Pet:
        if (containsAny(s,{"pet","companion"}) &&
            containsAny(s,{"create","init","spawn","load","summon","dismiss"}))
            return true;
        return false;

    default:
        return false;
    }
}

// ------------------------------------------------------------
// Build flows (sink + callgraph backtrace)
// ------------------------------------------------------------

std::vector<RuntimeCreationFlow>
RuntimeBacktraceBuilder::buildRuntimeFlows(
    RuntimeObjectKind kind,
    const RuntimeBacktraceConfig& cfg)
{
    std::vector<RuntimeCreationFlow> out;
    out.reserve(128);

    for (const auto& [canonName, fn] : m_index.functions)
    {
        if (!isRuntimeCreationSink(kind, canonName))
            continue;

        RuntimeCreationFlow flow;
        flow.objectKind   = kind;
        flow.sinkFunction = canonName;
        flow.chain.clear();

        std::unordered_set<std::string> visited;
        visited.reserve(4096);

        int budget = cfg.maxNodes;

        traceBack(
            canonName,
            flow.chain,
            cfg.maxDepth,
            visited,
            budget,
            cfg);

        out.push_back(std::move(flow));
    }

    return out;
}

// ------------------------------------------------------------
// CallGraph backtrace (merged)
// ------------------------------------------------------------

void RuntimeBacktraceBuilder::traceBack(
    const std::string& fn,
    std::vector<RuntimeBacktraceNode>& out,
    int depth,
    std::unordered_set<std::string>& visited,
    int& budget,
    const RuntimeBacktraceConfig& cfg) const
{
    if (depth <= 0 || budget <= 0)
        return;

    if (!visited.insert(fn).second)
        return;

    budget--;

    RuntimeBacktraceNode node;
    node.function = fn;

    auto callers = m_graph.callersOf(fn);

    if (cfg.maxCallersPerNode > 0 &&
        (int)callers.size() > cfg.maxCallersPerNode)
    {
        callers.resize((size_t)cfg.maxCallersPerNode);
    }

    for (const auto& caller : callers)
    {
        node.callers.push_back(caller);

        if (budget <= 0)
            break;

        if (!isLoaderBoundary(caller))
        {
            traceBack(
                caller,
                out,
                depth - 1,
                visited,
                budget,
                cfg);
        }
    }

    out.push_back(std::move(node));
}
