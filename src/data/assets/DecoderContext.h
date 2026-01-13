#pragma once
#include "data/global/ClassifiedFile.h"

namespace data::asset
{

struct DecoderContext
{
    const data::global::ClassifiedFile& file;
   // global::ClassifyDomain  origin = data::global::ClassifyDomain::Unknown;
};

}
