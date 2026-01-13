#pragma once

#include "data/global/LoadedFile.h"

namespace core::analyze
{

class AnalyzeBase
{
public:
    virtual ~AnalyzeBase() = default;

    // Analyze ONE loaded file or consume it into internal structures
    virtual bool analyze(data::global::LoadedFile& file) = 0;
};

}
