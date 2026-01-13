#pragma once

#include <string>
#include <unordered_map>
#include <vector>

namespace data::relations
{

enum class LoaderReadKind
{
    Unknown,
    Text,
    Binary,
    Script,
    Mixed
};

struct LoaderSignature
{
    std::string functionName;
    std::string sourceFile;

    LoaderReadKind readKind = LoaderReadKind::Unknown;

    std::vector<std::string> referencedExtensions; // .txt, .inc, .lua
    std::vector<std::string> referencedTokens;     // ITEM_*, ID, DEFINE
    std::vector<std::string> calledLoaders;        // Read*, Load*, Create*

    bool buildsRuntimeObject = false;
};

struct LoaderSignatureMap
{
    // ".txt" -> [LoadItemScript, LoadDefine, ...]
    std::unordered_map<std::string, std::vector<std::string>> byExtension;
};

}
