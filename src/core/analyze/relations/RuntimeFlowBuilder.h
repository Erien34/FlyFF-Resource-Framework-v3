#pragma once

#include <string>
#include <unordered_map>
#include "data/relations/LoaderSignature.h"
#include "data/relations/RuntimeFlow.h"

namespace core::analysis::relations
{
class RuntimeFlowBuilder
{
public:
    static data::relations::RuntimeFlow buildForItemDomain(
        const std::unordered_map<std::string, data::relations::LoaderSignature>& sigs);

private:
    static bool isLikelyItemRelated(const data::relations::LoaderSignature& sig);
    static int  scoreItemLoader(const data::relations::LoaderSignature& sig);
    static bool hasExt(const data::relations::LoaderSignature& sig, const char* ext);
    static bool nameHas(const std::string& s, const char* needle);
};
}
