#pragma once

#include <string>

namespace data::analysis
{

// ------------------------------------------------------------
// CreationPhase
//
// Beschreibt die kanonischen Phasen,
// die ein Runtime-Objekt beim Entstehen durchläuft.
//
// Diese Enum ist:
// - tool-seitig (Analyse / Mapping)
// - domain-agnostisch (Item, World, NPC, Skill, …)
// - stabil (darf sich extrem selten ändern)
// ------------------------------------------------------------
enum class CreationPhase
{
    Input,        // Rohdaten-Zufuhr (Load, Read, Parse)
    Interpret,    // Bedeutungszuweisung & Ableitung
    Validate,     // Regeln / Invarianten / Checks
    Initialize,   // Point of no return – Runtime-Objekt entsteht
    Integrate,    // Einbindung in Runtime-Zustand (Inventory, World, …)

    Unknown       // Fallback / unklassifiziert
};

// ------------------------------------------------------------
// Hilfsfunktion für Logging / Debug / Dumps
// ------------------------------------------------------------
inline const char* toString(CreationPhase phase)
{
    switch (phase)
    {
    case CreationPhase::Input:       return "Input";
    case CreationPhase::Interpret:   return "Interpret";
    case CreationPhase::Validate:    return "Validate";
    case CreationPhase::Initialize:  return "Initialize";
    case CreationPhase::Integrate:   return "Integrate";
    case CreationPhase::Unknown:     return "Unknown";
    default:                         return "Invalid";
    }
}

} // namespace data::analysis
