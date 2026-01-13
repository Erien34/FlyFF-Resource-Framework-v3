#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include "data/global/FunctionIndexStore.h"
#include "data/relations/CallGraph.h"

namespace core::analyze::relations
{

class CallGraphBuilder
{
public:
    explicit CallGraphBuilder(const data::global::FunctionIndexStore& index);

    // v3: baut CallGraph aus canonical FunctionIndexStore + Quelltext-Bodys
    data::relations::CallGraph build();

private:
    const data::global::FunctionIndexStore& m_index;

    // --- helpers ---
    static bool isLikelyKeyword(const std::string& name);
    static bool isNameChar(char c);

    static std::string toString(const data::global::LoadedFile& f);

    static std::string extractBodyForFunction(
        const std::string& content,
        const std::string& functionName
        );

    static std::vector<std::string> extractCalledNames(
        const std::string& body
        );

    // --- resolution helpers ---
    std::string resolveCanonicalCallee(
        const std::string& rawCallee,
        const std::unordered_map<std::string, std::vector<std::string>>& shortToCanon
        ) const;

    static std::string shortNameOf(const std::string& full);
};

} // namespace core::analyze::relations
