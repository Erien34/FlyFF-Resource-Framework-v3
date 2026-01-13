#include "Analyze.h"

#include <filesystem>

namespace fs = std::filesystem;

namespace core::source
{

Analyze::Analyze(data::global::ProjectContext& ctx)
    : m_ctx(ctx)
{
}

bool Analyze::analyze(data::global::LoadedFile& file)
{
    if (file.source.domain != data::global::ClassifyDomain::Source)
        return false;

    if (file.source.entry.absolutePath.empty())
        return false;

    const std::string base =
        extractBaseName(file.source.entry.absolutePath);

    auto& unit = m_ctx.sourceUnits[base];
    unit.baseName = base;

    const std::string ext = file.source.entry.extension;

    if (ext == ".h" || ext == "h")
        unit.header = &file;
    else if (ext == ".cpp" || ext == "cpp")
        unit.source = &file;

    extractFunctions(file);
    return true;
}

std::string Analyze::extractBaseName(const std::string& path)
{
    fs::path p(path);
    return p.stem().string();
}

void Analyze::extractFunctions(data::global::LoadedFile& file)
{
    if (file.rawData.empty())
        return;

    const char* ptr =
        reinterpret_cast<const char*>(file.rawData.data());

    if (!ptr)
        return;

    const std::string content(ptr, file.rawData.size());

    size_t pos = 0;
    while (true)
    {
        size_t openParen = content.find('(', pos);
        if (openParen == std::string::npos)
            break;

        size_t nameEnd = openParen;
        size_t nameStart = content.rfind(' ', nameEnd);
        if (nameStart == std::string::npos)
        {
            pos = openParen + 1;
            continue;
        }

        std::string name =
            content.substr(nameStart + 1,
                            nameEnd - nameStart - 1);

        if (name.empty())
        {
            pos = openParen + 1;
            continue;
        }

        auto& entry = m_ctx.functionMap.functions[name];
        entry.signature.name = name;

        size_t brace = content.find('{', openParen);
        size_t semicolon = content.find(';', openParen);

        if (brace != std::string::npos &&
            (semicolon == std::string::npos || brace < semicolon))
        {
            entry.signature.isDefinition = true;
            entry.definition = &file;
        }
        else if (semicolon != std::string::npos)
        {
            entry.signature.isDeclaration = true;
            entry.declarations.push_back(&file);
        }

        pos = openParen + 1;
    }
}

} // namespace core::source
