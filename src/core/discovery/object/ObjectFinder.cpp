#include "discovery/object/ObjectFinder.h"
#include "log/Log.h"


namespace core::discovery
{

ObjectFinder::ObjectFinder(data::global::ProjectContext& ctx)
    : m_ctx(ctx)
{
}

void ObjectFinder::run()
{
    Log::info("[ObjectDiscovery] Scanning FunctionMap");

    data::discovery::ObjectDiscoveryReport report;

    scanFunctionIndex(m_ctx.functionIndex, report);

    m_ctx.discovery.objectReport = std::move(report);
    m_ctx.discoveryPhase2Completed = true;

    Log::info(
        "[ObjectDiscovery] Objects found: " +
        std::to_string(m_ctx.discovery.objectReport.totalObjects()));
}

void ObjectFinder::scanFunctionIndex(
    const data::global::FunctionIndexStore& index,
    data::discovery::ObjectDiscoveryReport& report)
{
    struct Stats
    {
        int total = 0;
        bool hasCreate  = false;
        bool hasLoad    = false;
        bool hasUpdate  = false;
        bool hasDestroy = false;
    };

    std::unordered_map<std::string, Stats> tokens;

    // --------------------------------------------------
    // 1) Tokens aus canonical function names sammeln
    // --------------------------------------------------
    for (const auto& [canonName, _] : index.functions)
    {
        bool isLifecycle =
            canonName.find("create")  != std::string::npos ||
            canonName.find("load")    != std::string::npos ||
            canonName.find("init")    != std::string::npos ||
            canonName.find("spawn")  != std::string::npos ||
            canonName.find("update") != std::string::npos ||
            canonName.find("destroy")!= std::string::npos ||
            canonName.find("delete") != std::string::npos;

        if (!isLifecycle)
            continue;

        static const std::vector<std::string> verbs = {
            "create","load","init","spawn","update","destroy","delete","build"
        };

        for (const auto& v : verbs)
        {
            auto pos = canonName.find(v);
            if (pos == std::string::npos)
                continue;

            std::string token = canonName.substr(pos + v.size());
            if (token.size() < 3)
                continue;

            auto& s = tokens[token];
            s.total++;

            if (v == "create" || v == "init" || v == "build") s.hasCreate  = true;
            if (v == "load")                                  s.hasLoad    = true;
            if (v == "update")                                s.hasUpdate  = true;
            if (v == "destroy" || v == "delete")              s.hasDestroy = true;
        }
    }

    // --------------------------------------------------
    // 2) ObjectCandidate erzeugen
    // --------------------------------------------------
    for (const auto& [token, s] : tokens)
    {
        // Gate: kein Zufall, sondern Runtime-Relevanz
        if (s.total < 3)
            continue;

        data::object::ObjectCandidate obj;
        obj.name = token;

        // semantische Hinweise (Phase 2)
        obj.hasCreate  = s.hasCreate;
        obj.hasLoad    = s.hasLoad;
        obj.hasUpdate  = s.hasUpdate;
        obj.hasDestroy = s.hasDestroy;

        report.objects[token] = std::move(obj);
    }
}

std::string ObjectFinder::extractObjectName(const std::string& canonFn)
{
    // canonical function names like:
    // createplayer, loadplayer, updateplayerstate, ...

    static const std::vector<std::string> knownObjects = {
        "player",
        "account",
        "inventory",
        "party",
        "guild",
        "mail",
        "quest",
        "queststate",
        "pet"
    };

    for (const auto& obj : knownObjects)
    {
        if (canonFn.find(obj) != std::string::npos)
            return obj;
    }

    return {};
}

} // namespace core::discovery::object
