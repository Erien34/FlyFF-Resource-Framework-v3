#pragma once
#include "core/load/LoadBase.h"
#include "load/decoder/DecoderChain.h"

namespace core::asset
{

class Load final : public core::load::LoadBase
{
public:
    Load();

protected:
    bool loadImpl(const data::global::ClassifiedFile &cf,
                  data::global::LoadedFile& out) override;
private:
    core::load::DecoderChain m_chain;
};

}
