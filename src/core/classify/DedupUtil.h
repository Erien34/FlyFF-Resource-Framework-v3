#pragma once
#include "data/global/FileIndexStore.h"

inline int originPriority(data::global::FileOrigin o)
{
    using namespace data::global;
    switch (o)
    {
        case FileOrigin::Resource: return 3;
        case FileOrigin::Client:   return 2;
        case FileOrigin::Source:   return 1;
        default:                   return 0;
    }
}