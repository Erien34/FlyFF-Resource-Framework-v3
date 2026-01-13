#pragma once

#include "data/global/ClassifiedFile.h"
#include "data/global/LoadedFile.h"

namespace core::load
{

class LoadBase
{
public:
    virtual ~LoadBase() = default;

    // Öffentliche API (Phase Entry)
    bool load(const data::global::ClassifiedFile& cf,
              data::global::LoadedFile& out)
    {
        out.source = cf;
        return loadImpl(cf, out);
    }

protected:
    // Domain-spezifische Implementierung
    virtual bool loadImpl(const data::global::ClassifiedFile& cf,
                          data::global::LoadedFile& out) = 0;
};

}