#include "PostKernelFlowBuilder.h"

#include <cctype>
#include <queue>
#include <algorithm>

using namespace core::analyze::relations;

PostKernelFlowBuilder::PostKernelFlowBuilder(
    const data::global::FunctionIndexStore& index,
    const data::relations::CallGraph& graph)
    : m_index(index), m_graph(graph)
{}

std::string PostKernelFlowBuilder::canon(const std::string& maybeRawOrCanon, bool allowAliasFallback) const
{
    // already canonical?
    if (m_index.functions.find(maybeRawOrCanon) != m_index.functions.end())
        return maybeRawOrCanon;

    if (!allowAliasFallback)
        return maybeRawOrCanon;

    auto it = m_index.aliasMap.find(maybeRawOrCanon);
    if (it != m_index.aliasMap.end())
        return it->second;

    return maybeRawOrCanon;
}

std::vector<data::relations::PostKernelFlow>
PostKernelFlowBuilder::build(
    data::relations::RuntimeObjectKind kind,
    const std::vector<std::string>& startFunctions,
    const PostKernelFlowConfig& cfg)
{
    std::vector<data::relations::PostKernelFlow> out;
    out.reserve(startFunctions.size());

    for (const auto& startFnAny : startFunctions)
    {
        const std::string startFn = canon(startFnAny, cfg.allowAliasFallback);

        data::relations::PostKernelFlow flow;
        flow.objectKind = kind;
        flow.startFunction = startFn;

        if (!cfg.seedEvidence.empty())
        {
            data::relations::PostKernelNode seed;
            seed.role = data::relations::PostKernelRole::Use;
            for (const auto& f : cfg.seedEvidence)
                seed.evidence.push_back(f);
            flow.nodes.push_back(std::move(seed));
        }

        // BFS/Layered traversal
        std::queue<std::pair<std::string,int>> q;
        std::unordered_set<std::string> visited;

        q.push({startFn, 0});
        visited.insert(startFn);

        while (!q.empty())
        {
            auto [fnAny, depth] = q.front();
            q.pop();

            const std::string fn = canon(fnAny, cfg.allowAliasFallback);

            if (cfg.maxNodes > 0 && (int)flow.nodes.size() >= cfg.maxNodes)
                break;

            data::relations::PostKernelNode node;
            node.function = fn;

            // CallGraph enthält canonical keys (soll)
            auto calleesRaw = m_graph.calleesOf(fn);
            node.callees.clear();
            node.callees.reserve(calleesRaw.size());

            std::vector<std::string> callees;
            callees.reserve(calleesRaw.size());

            for (auto& c : calleesRaw)
            {
                const std::string cc = canon(c, cfg.allowAliasFallback);
                node.callees.push_back(cc);
                callees.push_back(cc);
            }

            node.role = detectRole(fn, cfg, node.evidence);

            flow.nodes.push_back(std::move(node));

            if (depth >= cfg.maxDepth)
                continue;

            for (const auto& callee : callees)
            {
                if (callee.empty())
                    continue;

                if (cfg.stopAtLoaderBoundary && isLoaderBoundary(callee))
                    continue;

                if (cfg.useRelevanceFilter && !isRelevantFunction(callee, cfg))
                    continue;

                if (visited.insert(callee).second)
                    q.push({callee, depth + 1});
            }
        }

        out.push_back(std::move(flow));
    }

    return out;
}

// ---------------- role detection ----------------

data::relations::PostKernelRole PostKernelFlowBuilder::detectRole(
    const std::string& functionName, // canonical
    const PostKernelFlowConfig& cfg,
    std::vector<std::string>& outEvidence) const
{
    using PKR = data::relations::PostKernelRole;

    outEvidence.clear();

    // --------------------------------------------------
    // FunctionEntry lookup (canonical)
    // --------------------------------------------------
    auto it = m_index.functions.find(functionName);
    if (it == m_index.functions.end() || it->second.definition == nullptr)
    {
        // fallback: Namensheuristik
        const std::string s = shortName(functionName);

        if (s.rfind("Register",0)==0 || s.find("Insert")!=std::string::npos)
        {
            outEvidence.push_back("name:register/insert");
            return PKR::Registry;
        }
        if (s.rfind("Resolve",0)==0)
        {
            outEvidence.push_back("name:resolve");
            return PKR::Resolve;
        }
        if (s.rfind("Load",0)==0)
        {
            outEvidence.push_back("name:load");
            return PKR::Load;
        }
        if (s.rfind("Create",0)==0 || s.rfind("Build",0)==0)
        {
            outEvidence.push_back("name:create");
            return PKR::Create;
        }
        if (s.rfind("Set",0)==0 || s.rfind("Apply",0)==0)
        {
            outEvidence.push_back("name:set/apply");
            return PKR::Attach;
        }

        return PKR::Unknown;
    }

    // --------------------------------------------------
    // Body-Analyse
    // --------------------------------------------------
    const auto content = toString(*it->second.definition);
    const std::string rawName = rawForCanonical(functionName);
    const auto body = extractBodyForFunction(content, rawName);
    if (body.empty())
        return PKR::Unknown;

    auto has = [&](const std::string& tok)
    {
        return body.find(tok) != std::string::npos;
    };

    // 1) Registry
    if (has("insert(") || has("emplace") || has("map[") ||
        has("unordered_map[") || has("Register") || has("registry"))
    {
        outEvidence.push_back("body:registry");
        return PKR::Registry;
    }

    // 2) Resolve (Asset / IO)
    if (has("Read") || has("Open") || has("Decrypt") ||
        has("Texture") || has("Model") || has("Mesh") ||
        has("O3D") || has("LoadFile") || has("LoadScript"))
    {
        outEvidence.push_back("body:resolve");
        return PKR::Resolve;
    }

    // 3) Lifecycle
    if (has("Create") || has("Build"))
    {
        outEvidence.push_back("lifecycle:create");
        return PKR::Create;
    }
    if (has("Load"))
    {
        outEvidence.push_back("lifecycle:load");
        return PKR::Load;
    }
    if (has("Spawn"))
    {
        outEvidence.push_back("lifecycle:spawn");
        return PKR::Spawn;
    }
    if (has("Destroy") || has("Delete") || has("Release"))
    {
        outEvidence.push_back("lifecycle:destroy");
        return PKR::Destroy;
    }

    // 4) RuntimeState (Update / Mutation)
    bool isMutation =
        has("Set")      || has("Add")     || has("Remove") ||
        has("Update")   || has("Modify")  ||
        has("Damage")   || has("Heal")    || has("Regen")  ||
        has("Move")     || has("Teleport")||
        has("Rotate")   || has("Buff")    || has("Debuff") ||
        has("Status")   || has("Cooldown")||
        has("Tick");

    if (isMutation)
    {
        outEvidence.push_back("state:update");
        return PKR::Update;
    }

    // 5) Attach (Beziehungen / Referenzen)
    if (has("->") && has("="))
    {
        bool hitSeed = false;
        for (const auto& f : cfg.seedFields)
        {
            if (!f.empty() && body.find(f) != std::string::npos)
            {
                hitSeed = true;
                outEvidence.push_back("attach:seedField:" + f);
                break;
            }
        }

        if (cfg.seedFields.empty() || hitSeed)
        {
            if (!hitSeed)
                outEvidence.push_back("attach:assign");
            return PKR::Attach;
        }
    }

    // 6) Use
    if (has("if(") || has("switch") || has("case ") ||
        has("&") || has("flag") || has("Check"))
    {
        outEvidence.push_back("use:branch/flag");
        return PKR::Use;
    }

    return PKR::Unknown;
}

bool PostKernelFlowBuilder::isRelevantFunction(
    const std::string& functionName, // canonical
    const PostKernelFlowConfig& cfg) const
{
    const std::string s = shortName(functionName);

    static const std::vector<std::string> always = {
        "Create","Build","Init","Load","Read","Resolve","Register","Insert","Add","Set","Apply"
    };
    for (const auto& p : always)
        if (s.find(p) != std::string::npos)
            return true;

    // Seed-Felder im Body?
    auto it = m_index.functions.find(functionName);
    if (it == m_index.functions.end() || it->second.definition == nullptr)
        return false;

    const auto content = toString(*it->second.definition);
    const auto body = extractBodyForFunction(content, functionName);

    for (const auto& f : cfg.seedFields)
        if (!f.empty() && body.find(f) != std::string::npos)
            return true;

    static const std::vector<std::string> assetTok = {
        "icon","model","mesh","tex","texture","sound","sfx","motion","o3d","path"
    };
    for (const auto& t : assetTok)
        if (body.find(t) != std::string::npos)
            return true;

    return false;
}

// ---------------- helpers ----------------

std::string PostKernelFlowBuilder::toString(const data::global::LoadedFile& f)
{
    if (f.rawData.empty())
        return {};
    const char* ptr = reinterpret_cast<const char*>(f.rawData.data());
    if (!ptr)
        return {};
    return std::string(ptr, f.rawData.size());
}

static bool isNameCharPK(char c)
{
    return std::isalnum((unsigned char)c) || c=='_' || c==':' || c=='~';
}

std::string PostKernelFlowBuilder::rawForCanonical(
    const std::string& canonical) const
{
    // aliasMap: raw -> canonical
    for (const auto& pair : m_index.aliasMap)
    {
        if (pair.second == canonical)
            return pair.first;
    }

    // Fallback: besser als nichts
    return canonical;
}

std::string PostKernelFlowBuilder::extractBodyForFunction(const std::string& content, const std::string& functionName)
{
    const std::string needle = functionName + "(";
    size_t pos = 0;

    while (true)
    {
        size_t hit = content.find(needle, pos);
        if (hit == std::string::npos)
            return {};

        if (hit > 0 && isNameCharPK(content[hit - 1]))
        {
            pos = hit + 1;
            continue;
        }

        size_t openParen = hit + functionName.size();
        size_t brace = content.find('{', openParen);
        if (brace == std::string::npos)
            return {};

        size_t semicolon = content.find(';', openParen);
        if (semicolon != std::string::npos && semicolon < brace)
        {
            pos = hit + 1;
            continue;
        }

        int depth = 0;
        size_t i = brace;
        for (; i < content.size(); ++i)
        {
            if (content[i] == '{') depth++;
            else if (content[i] == '}')
            {
                depth--;
                if (depth == 0)
                    return content.substr(brace + 1, i - (brace + 1));
            }
        }
        return {};
    }
}

std::string PostKernelFlowBuilder::shortName(const std::string& fn)
{
    const auto p = fn.rfind("::");
    if (p == std::string::npos)
        return fn;
    return fn.substr(p + 2);
}

bool PostKernelFlowBuilder::isLoaderBoundary(const std::string& fn)
{
    const std::string s = shortName(fn);
    static const std::vector<std::string> prefixes = {"Load","Read","LoadTxt","LoadDefine","LoadScript"};
    for (const auto& p : prefixes)
        if (s.rfind(p, 0) == 0)
            return true;
    return false;
}
