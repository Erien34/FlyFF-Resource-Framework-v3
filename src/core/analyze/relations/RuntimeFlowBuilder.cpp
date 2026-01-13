#include "RuntimeFlowBuilder.h"

#include <algorithm>
#include <cctype>

namespace core::analysis::relations
{
using namespace data::relations;

static std::string toLower(std::string s)
{
    for (char& c : s)
        c = (char)std::tolower((unsigned char)c);
    return s;
}

bool RuntimeFlowBuilder::nameHas(const std::string& s, const char* needle)
{
    auto ls = toLower(s);
    auto ln = toLower(std::string(needle));
    return ls.find(ln) != std::string::npos;
}

bool RuntimeFlowBuilder::hasExt(const LoaderSignature& sig, const char* ext)
{
    for (const auto& e : sig.referencedExtensions)
        if (e == ext) return true;
    return false;
}

// Grober "Item-Relevance" Gate (sehr wichtig, sonst 8k+ Treffer)
bool RuntimeFlowBuilder::isLikelyItemRelated(const LoaderSignature& sig)
{
    // Name / Datei sind oft schon genug
    if (nameHas(sig.functionName, "item")) return true;
    if (nameHas(sig.functionName, "propitem")) return true;
    if (nameHas(sig.functionName, "specitem")) return true;
    if (nameHas(sig.sourceFile, "item")) return true;

    // Token-Liste (falls du später stärkere Tokens extrahierst)
    for (const auto& t : sig.referencedTokens)
    {
        if (nameHas(t, "item")) return true;
        if (nameHas(t, "propitem")) return true;
        if (nameHas(t, "define")) return true;
    }

    return false;
}

static bool isPrimaryLoader(const LoaderSignature& sig)
{
    const std::string& fn = sig.functionName;

    // harte Ausschlüsse
    if (fn.find("CWnd") != std::string::npos) return false;
    if (fn.find("OnInitialUpdate") != std::string::npos) return false;
    if (fn.find("Get") == 0) return false;

    // MUSS Loader-Charakter haben
    bool nameLooksLikeLoader =
        fn.find("Load")   != std::string::npos ||
        fn.find("Read")   != std::string::npos ||
        fn.find("Parse")  != std::string::npos ||
        fn.find("Init")   != std::string::npos;

    if (!nameLooksLikeLoader)
        return false;

    // MUSS Dateien berühren
    return !sig.referencedExtensions.empty();
}

// Scoring: wir ranken Kandidaten, um "Top N" sinnvoll zu loggen
int RuntimeFlowBuilder::scoreItemLoader(const LoaderSignature& sig)
{
    int score = 0;

    // starke Hinweise
    if (nameHas(sig.functionName, "propitem")) score += 50;
    if (nameHas(sig.functionName, "loadprop")) score += 40;
    if (nameHas(sig.functionName, "load")    ) score += 10;
    if (nameHas(sig.functionName, "read")    ) score += 10;
    if (nameHas(sig.functionName, "script")  ) score += 10;
    if (nameHas(sig.functionName, "define")  ) score += 20;

    // Extensions sind harte Signale
    if (hasExt(sig, ".inc")) score += 30;
    if (hasExt(sig, ".txt")) score += 30;
    if (hasExt(sig, ".lua")) score += 10; // evtl später

    // readKind kann helfen (wenn du ihn sauber setzt)
    if (sig.readKind == LoaderReadKind::Text)   score += 10;
    if (sig.readKind == LoaderReadKind::Binary) score += 2;

    // Runtime Creator
    if (nameHas(sig.functionName, "createitem")) score += 25;

    // Mini-Penalties: zu generische Namen
    if (sig.functionName.size() < 6) score -= 5;

    return score;
}

RuntimeFlow RuntimeFlowBuilder::buildForItemDomain(
    const std::unordered_map<std::string, LoaderSignature>& sigs)
{
    RuntimeFlow flow;
    flow.domain = "Item";

    RuntimeFlowStep loadDefines{ "LoadItemDefines" };
    RuntimeFlowStep loadText   { "LoadItemText" };
    RuntimeFlowStep createRt   { "CreateItemRuntime" };

    for (const auto& [name, sig] : sigs)
    {
        if (!isPrimaryLoader(sig))
            continue;

        for (const auto& ext : sig.referencedExtensions)
        {
            if (ext == ".inc")
                loadDefines.functions.push_back(name);
            else if (ext == ".txt")
                loadText.functions.push_back(name);
        }

        if (sig.functionName.find("CreateItem") != std::string::npos ||
            sig.functionName.find("BuildItem")  != std::string::npos)
        {
            createRt.functions.push_back(name);
        }
    }

    if (!loadDefines.functions.empty())
        flow.steps.push_back(std::move(loadDefines));
    if (!loadText.functions.empty())
        flow.steps.push_back(std::move(loadText));
    if (!createRt.functions.empty())
        flow.steps.push_back(std::move(createRt));

    return flow;
}

} // namespace
