#pragma once

#include "LoadBase.h"
#include <memory>
#include <vector>

namespace core::load
{

class CompositeLoader final : public LoadBase
{
public:
    CompositeLoader();

protected:
    bool loadImpl(const data::global::ClassifiedFile& cf,
                  data::global::LoadedFile& out) override;

private:
    std::vector<std::unique_ptr<LoadBase>> m_domainLoaders;
};

}