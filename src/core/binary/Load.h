#pragma once
#include "core/load/LoadBase.h"

namespace core::binary
{

class Load final : public core::load::LoadBase
{
protected:
    bool loadImpl(const data::global::ClassifiedFile& cf,
                  data::global::LoadedFile& out) override;
};

}
