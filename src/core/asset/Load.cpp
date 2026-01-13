#include "Load.h"
#include <fstream>
#include "load/decoder/O3DDecryptor.h"

namespace core::asset
{
static bool readBinary(const std::string& path,
                       std::vector<std::uint8_t>& out)
{
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;

    in.seekg(0, std::ios::end);
    const size_t size = static_cast<size_t>(in.tellg());
    in.seekg(0, std::ios::beg);

    out.resize(size);
    in.read(reinterpret_cast<char*>(out.data()), size);
    return true;
}

Load::Load()
{
    // Reihenfolge ist KRITISCH
    m_chain.add(std::make_unique<load::O3DDecryptor>());
    //m_chain.add(std::make_unique<O3DDecoder>());
}

bool Load::loadImpl(const data::global::ClassifiedFile& cf,
                    data::global::LoadedFile& out)
{
    if (cf.domain != data::global::ClassifyDomain::Asset)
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
