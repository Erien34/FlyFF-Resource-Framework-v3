#include "Analyze.h"

#include <sstream>
#include <algorithm>
#include <cctype>

namespace core::text
{

Analyze::Analyze(data::global::ProjectContext& ctx)
    : m_ctx(ctx)
{
}

bool Analyze::analyze(data::global::LoadedFile& file)
{
    if (file.source.domain != data::global::ClassifyDomain::Text)
        return false;

    if (file.rawData.empty())
        return false;

    const std::string content(
        reinterpret_cast<const char*>(file.rawData.data()),
        file.rawData.size()
    );

    auto& doc =
        m_ctx.text.documents[file.source.entry.absolutePath];

    doc.path      = file.source.entry.absolutePath;
    doc.extension = file.source.entry.extension;
    doc.lines.clear();

    std::istringstream in(content);
    std::string line;
    std::size_t lineNo = 0;

    while (std::getline(in, line))
    {
        ++lineNo;

        std::string normalized = normalizeLine(line);
        if (isIgnorableLine(normalized))
            continue;

        doc.lines.push_back({
            normalized,
            lineNo
        });
    }

    return true;
}

bool Analyze::isIgnorableLine(const std::string& line)
{
    if (line.empty())
        return true;

    // bewusst simpel – erweiterbar
    if (line.starts_with("//"))
        return true;
    if (line.starts_with("#"))
        return true;
    if (line.starts_with(";"))
        return true;

    return false;
}

std::string Analyze::normalizeLine(const std::string& line)
{
    std::string out = line;

    // trim left
    out.erase(out.begin(),
        std::find_if(out.begin(), out.end(),
            [](unsigned char c){ return !std::isspace(c); }));

    // trim right
    out.erase(
        std::find_if(out.rbegin(), out.rend(),
            [](unsigned char c){ return !std::isspace(c); }).base(),
        out.end());

    return out;
}

} // namespace core::text
