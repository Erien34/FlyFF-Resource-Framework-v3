#pragma once

#include <string>
#include "data/global/LoadedFile.h"

namespace data::global
{

struct SourceUnit
{
    std::string baseName; // z.B. "Item", "Player"

    data::global::LoadedFile* header = nullptr; // .h
    data::global::LoadedFile* source = nullptr; // .cpp
};

}