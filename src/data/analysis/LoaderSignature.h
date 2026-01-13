#pragma once

#include <string>
#include <vector>
#include <unordered_set>

namespace data::analysis
{

enum class LoaderKind
{
    Unknown,
    TextTable,
    BinaryTable,
    Script,
    Mixed
};

struct LoaderSignature
{
    std::string functionName;
    std::string sourceFile;

    LoaderKind kind = LoaderKind::Unknown;

    // Signale
    bool usesFileIO      = false; // fopen, ReadFile, etc.
    bool usesTokenizer   = false; // strtok, split, sscanf
    bool usesBinaryRead  = false; // fread, Read*
    bool usesLoop        = false; // for/while over data
    bool usesFactory     = false; // CreateItem, new Item

    // Tokens / Keywords
    std::unordered_set<std::string> keywords;

    // Welche Items/Relations referenzieren diesen Loader
    std::unordered_set<std::string> relatedItemTexts;
};

} // namespace data::analysis