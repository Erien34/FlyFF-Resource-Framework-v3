#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include "data/relations/RuntimeFlow.h"

namespace data::relations
{

/**
 * RelationStore
 *
 * Zentrale, reine Datenstruktur für alle Analyse-Relationen.
 *
 * ❗ Enthält KEINE Logik
 * ❗ Enthält KEINE Analyse
 * ❗ Enthält KEINE Heuristiken
 *
 * Wird von Analyze-Buildern befüllt
 * Wird von weiteren Buildern gelesen
 */
class RelationStore
{
public:
    // =============================
    // Function call relations
    // =============================

    /// caller -> callees
    void addFunctionCall(
        const std::string& caller,
        const std::string& callee
    )
    {
        m_callees[caller].insert(callee);
        m_callers[callee].insert(caller);

        m_allFunctions.insert(caller);
        m_allFunctions.insert(callee);
    }

    /// Alle bekannten Funktionen
    const std::unordered_set<std::string>& allFunctions() const
    {
        return m_allFunctions;
    }

    /// Liefert alle direkten Caller einer Funktion
    const std::unordered_set<std::string>& functionCallersOf(
        const std::string& fn
    ) const
    {
        static const std::unordered_set<std::string> empty;

        auto it = m_callers.find(fn);
        if (it == m_callers.end())
            return empty;

        return it->second;
    }

    /// Liefert alle direkten Callees einer Funktion
    const std::unordered_set<std::string>& functionCalleesOf(
        const std::string& fn
    ) const
    {
        static const std::unordered_set<std::string> empty;

        auto it = m_callees.find(fn);
        if (it == m_callees.end())
            return empty;

        return it->second;
    }

    // =============================
    // Runtime flows
    // =============================

    void setRuntimeRuntimeFlows(
        std::vector<RuntimeCreationFlow> flows
    )
    {
        m_RuntimeFlows = std::move(flows);
    }

    const std::vector<RuntimeCreationFlow>& runtimeRuntimeFlows() const
    {
        return m_RuntimeFlows;
    }

private:
    // Function graph
    std::unordered_map<std::string, std::unordered_set<std::string>> m_callers;
    std::unordered_map<std::string, std::unordered_set<std::string>> m_callees;
    std::unordered_set<std::string> m_allFunctions;

    // Runtime creation flows
    std::vector<RuntimeCreationFlow> m_RuntimeFlows;
};

} // namespace data::relations
