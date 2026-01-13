#pragma once

#include <vector>
#include "FunctionSignature.h"
#include "data/global/LoadedFile.h"

namespace data::global
{

struct FunctionEntry
{
    FunctionSignature signature;

    // Mehrere Deklarationen möglich (.h)
    std::vector<data::global::LoadedFile*> declarations;

    // In der Regel genau eine Definition (.cpp)
    data::global::LoadedFile* definition = nullptr;
};

}
