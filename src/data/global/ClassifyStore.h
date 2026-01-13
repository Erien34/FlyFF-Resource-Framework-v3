#pragma once

#include <vector>
#include "data/global/ClassifiedFile.h"

namespace data::global
{
struct ClassifyStore
{
    std::vector<ClassifiedFile> files;
    void clear() { files.clear(); }
};
} // namespace data::global
