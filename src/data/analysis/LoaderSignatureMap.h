#pragma once

#include <unordered_map>
#include "LoaderSignature.h"

namespace data::analysis
{

struct LoaderSignatureMap
{
    std::unordered_map<std::string, LoaderSignature> loaders;
};

} // namespace data::analysis
