#pragma once
#include <string>
#include <cstdint>

namespace data::global
{
struct BinaryInfo
{
    std::string path;
    std::string extension;
    std::uint64_t size = 0;
};
}