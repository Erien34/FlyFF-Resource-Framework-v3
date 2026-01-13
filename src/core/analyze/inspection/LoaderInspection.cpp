#include "LoaderInspection.h"

#include <string_view>

using namespace data::analysis;
using namespace data::global;

namespace core::analysis::inspection
{

LoaderInspection::LoaderInspection(ProjectContext& ctx)
    : m_ctx(ctx)
{
}

LoaderSignatureMap LoaderInspection::build()
{
    LoaderSignatureMap map;

    for (const auto& [id, fn] : m_ctx.functionMap.functions)
    {
        // Nur definierte Funktionen
        if (!fn.definition)
            continue;

        const std::string& name = fn.signature.name;

        // Grober Loader-Filter
        if (name.find("Load") == std::string::npos &&
            name.find("Read") == std::string::npos &&
            name.find("Init") == std::string::npos &&
            name.find("Create") == std::string::npos)
            continue;

        LoaderSignature sig;
        sig.functionName = name;
        sig.sourceFile =
            fn.definition->source.entry.absolutePath;

        inspectFunction(fn, sig);

        map.loaders[name] = std::move(sig);
    }

    return map;
}

void LoaderInspection::inspectFunction(
    const FunctionEntry& fn,
    LoaderSignature& sig)
{
    const auto* def = fn.definition;
    if (!def || def->rawData.empty())
        return;

    std::string_view body(
        reinterpret_cast<const char*>(def->rawData.data()),
        def->rawData.size()
    );

    // Primitive Signals (Phase 1!)
    auto contains = [&](std::string_view s)
    {
        return body.find(s) != std::string_view::npos;
    };

    sig.usesFileIO =
        contains("fopen") || contains("ReadFile") || contains("ifstream");

    sig.usesBinaryRead =
        contains("fread") || contains("Read") || contains("memcpy");

    sig.usesTokenizer =
        contains("strtok") || contains("sscanf") || contains("split");

    sig.usesLoop =
        contains("for") || contains("while");

    sig.usesFactory =
        contains("new ") || contains("Create");

    // Heuristische Klassifikation
    if (sig.usesBinaryRead)
        sig.kind = LoaderKind::BinaryTable;
    else if (sig.usesTokenizer)
        sig.kind = LoaderKind::TextTable;
}

} // namespace core::analysis::inspection
