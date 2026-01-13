#pragma once

#include "data/manifest/ManifestDocument.h"
#include <string>

namespace core::manifest
{

class ManifestLoader
{
public:
    static data::manifest::ManifestDocument loadFromFile(
        const std::string& path
    );
};

} // namespace core::manifest
