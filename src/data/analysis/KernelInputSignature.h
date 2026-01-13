#pragma once

#include <string>
#include <unordered_set>

namespace data::analysis
{

struct KernelInputSignature
{
    std::unordered_set<std::string> required;
    std::unordered_set<std::string> optional;

    void merge(const KernelInputSignature& other)
    {
        required.insert(other.required.begin(), other.required.end());
        optional.insert(other.optional.begin(), other.optional.end());
    }
};

}
