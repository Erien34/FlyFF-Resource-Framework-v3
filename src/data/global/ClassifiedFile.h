#pragma once
#include "FileIndexStore.h"

namespace data::global
{
    enum class ClassifyDomain
    {
        None,
        Text,
        Binary,
        Asset,
        Source
    };

    struct ClassifiedFile
    {
        FileEntry       entry;
        TechKind        kind;
        ClassifyDomain  domain;
        uint64_t        contentHash = 0;
    };
}
