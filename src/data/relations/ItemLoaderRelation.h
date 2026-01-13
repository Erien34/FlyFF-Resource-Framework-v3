#pragma once

#include <string>
#include <unordered_map>
#include <vector>

namespace data::relations
{

struct LoaderEvidence
{
    std::string functionName;
    std::string sourceFile;
    std::string matchedToken; // z.B. ItemID, Filename, Keyword
};

struct ItemLoaderRelation
{
    std::string itemTextFile;               // absolute path
    std::vector<LoaderEvidence> evidences;  // wer liest es (indizienbasiert)

    std::string itemTextPath;
    std::vector<std::string> loaderFunctions;
};

struct RelationStats
{
    size_t itemFilesWithRelations = 0;
    size_t totalEvidences         = 0;
    size_t maxEvidencesPerItem    = 0;

    std::unordered_map<std::string, size_t> loaderFunctionCounts;
};

} // namespace data::relations
