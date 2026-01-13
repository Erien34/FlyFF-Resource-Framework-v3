#pragma once

#include <vector>
#include <cstdint>

#include "data/global/ClassifiedFile.h"

namespace data::global
{

struct LoadedFile
{
    ClassifiedFile source;
    ClassifiedFile text;

    // roher Dateiinhalt (nach Load, vor Analyze/Parse)
    std::vector<std::uint8_t> rawData;

    // Flags für spätere Phasen
    bool decrypted  = false;
    bool compressed = false;
};

}
