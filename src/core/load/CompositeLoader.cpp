#include "CompositeLoader.h"

#include "core/asset/Load.h"
#include "core/binary/Load.h"
#include "core/text/Load.h"
#include "core/source/Load.h"

namespace core::load
{

CompositeLoader::CompositeLoader()
{
    m_domainLoaders.emplace_back(
        std::make_unique<core::asset::Load>());
    m_domainLoaders.emplace_back(
        std::make_unique<core::binary::Load>());
    m_domainLoaders.emplace_back(
        std::make_unique<core::text::Load>());
    m_domainLoaders.emplace_back(
        std::make_unique<core::source::Load>());
}

bool CompositeLoader::loadImpl(const data::global::ClassifiedFile& cf,
                               data::global::LoadedFile& out)
{
    for (const auto& loader : m_domainLoaders)
    {
        if (loader->load(cf, out))
            return true;
    }
    return false;
}

}
