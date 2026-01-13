#pragma once
#include "core/load/decoder/DecoderBase.h"
#include "load/decoder/DecoderBase.h"

namespace core::load
{

class O3DDecryptor final : public DecoderBase
{
public:
    bool canDecode(const data::asset::DecoderContext& ctx,
                   const std::vector<uint8_t>&) const override;

    bool decode(const data::asset::DecoderContext& ctx,
                std::vector<uint8_t>& data) override;
};

}
