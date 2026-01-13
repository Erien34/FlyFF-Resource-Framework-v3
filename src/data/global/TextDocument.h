#pragma once

#include <string>
#include <vector>

namespace data::global
{

struct TextLine
{
    std::string raw;        // Originalzeile (bereinigt)
    size_t      lineNumber; // Original-Zeilennummer
};

struct TextDocument
{
    std::string              path;
    std::string              extension;
    std::vector<TextLine>    lines;
};

}
