#include "Load.h"
#include <fstream>

namespace core::binary
{

bool Load::loadImpl(const data::global::ClassifiedFile& cf,
                     data::global::LoadedFile& out)
{
    if (cf.domain != data::global::ClassifyDomain::Binary)
        return false;

    std::ifstream in(cf.entry.absolutePath, std::ios::binary);
    if (!in.is_open())
        return false;

    in.seekg(0, std::ios::end);
    const size_t size = static_cast<size_t>(in.tellg());
    in.seekg(0, std::ios::beg);

    out.rawData.resize(size);
    in.read(reinterpret_cast<char*>(out.rawData.data()), size);

    return true;
}

}
