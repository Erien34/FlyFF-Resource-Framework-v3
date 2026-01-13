#pragma once

#include "relations/LoaderSignature.h"
#include <string>
#include <unordered_map>
#include <vector>

namespace data::relations
{

struct ItemLoaderSubset
{
    // z.B. ".txt" -> [LoadItemScript, LoadItemDefine]
    std::unordered_map<std::string, std::vector<std::string>> byExtension;

    // Loader-Name -> Signature
    std::unordered_map<std::string, LoaderSignature> loaders;
};

} // namespace data::relations
