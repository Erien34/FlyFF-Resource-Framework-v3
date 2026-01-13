#pragma once
#include <vector>
#include <cstdint>
#include "data/assets/DecoderContext.h"

namespace core::load
{

class DecoderBase
{
public:
    virtual ~DecoderBase() = default;

    // entscheidet: interessiert mich diese Datei?
    virtual bool canDecode(const data::asset::DecoderContext& ctx,
                           const std::vector<uint8_t>& data) const = 0;

    // transformiert Daten IN PLACE
    virtual bool decode(const data::asset::DecoderContext& ctx,
                        std::vector<uint8_t>& data) = 0;
};

}
