#pragma once
#include <memory>
#include <vector>
#include "DecoderBase.h"

namespace core::load
{

class DecoderChain
{
public:
    void add(std::unique_ptr<DecoderBase> d)
    {
        m_decoders.emplace_back(std::move(d));
    }

    void run(const data::asset::DecoderContext& ctx,
             std::vector<uint8_t>& data)
    {
        for (auto& d : m_decoders)
        {
            if (d->canDecode(ctx, data))
            {
                d->decode(ctx, data);
            }
        }
    }

private:
    std::vector<std::unique_ptr<DecoderBase>> m_decoders;
};

}