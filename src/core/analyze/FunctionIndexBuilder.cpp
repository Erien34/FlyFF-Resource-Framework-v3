#include "FunctionIndexBuilder.h"
#include "log/Log.h"
#include "core/manifest/EvidenceNormalizer.h"

using namespace data::global;

namespace core::analyze
{

FunctionIndexBuilder::FunctionIndexBuilder(ProjectContext& ctx)
    : m_ctx(ctx)
{
}

std::string FunctionIndexBuilder::canonicalize(const std::string& rawName) const
{
    // 🔑 EINMAL normalisieren – ab hier nie wieder
    return core::manifest::EvidenceNormalizer::norm(rawName);
}

void FunctionIndexBuilder::run()
{
    Log::info("[FunctionIndex] Building function index");

    m_ctx.functionIndex.clear();

    for (const auto& [rawName, fn] : m_ctx.functionMap.functions)
    {
        std::string canon = canonicalize(rawName);

        // Alias speichern (Debug / Trace)
        m_ctx.functionIndex.aliasMap[rawName] = canon;

        auto& entry = m_ctx.functionIndex.functions[canon];

        if (entry.signature.name.empty())
        {
            // erste Sichtung → Basis übernehmen
            entry.signature = fn.signature;
            entry.signature.name = canon;
        }

        // alle Deklarationen sammeln
        for (auto* decl : fn.declarations)
            entry.declarations.push_back(decl);

        // Definition bevorzugen
        if (fn.definition)
            entry.definition = fn.definition;
    }

    Log::info(
        "[FunctionIndex] Raw=" +
        std::to_string(m_ctx.functionMap.functions.size()) +
        " Canonical=" +
        std::to_string(m_ctx.functionIndex.size())
    );
}

} // namespace core::analyze
