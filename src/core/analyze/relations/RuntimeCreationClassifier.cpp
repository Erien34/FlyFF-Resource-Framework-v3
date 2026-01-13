#include "RuntimeCreationClassifier.h"

using namespace core::analyze::relations;
using namespace data::relations;

// ---------------- Public API ----------------

RuntimeCreationGroups
RuntimeCreationClassifier::classify(
    const std::vector<RuntimeCreationFlow>& flows
)
{
    RuntimeCreationGroups groups;

    for (const auto& flow : flows)
    {
        auto kind = classifyFlow(flow);
        groups[kind].push_back(&flow);
    }

    return groups;
}

// ---------------- Classification ----------------

RuntimeCreationAuthority
RuntimeCreationClassifier::classifyFlow(
    const RuntimeCreationFlow& flow
    )
{
    const std::string& fn = flow.sinkFunction;
    using K = data::relations::RuntimeObjectKind;

    // =========================================================
    // Account = reiner Kontext, niemals "Creation"
    // =========================================================
    if (contains(fn, "Login") || contains(fn, "Auth"))
        return RuntimeCreationAuthority::Auth;

    // =========================================================
    // Strong signals (objekterzeugende Systeme)
    // =========================================================
    if (contains(fn, "Drop"))
        return RuntimeCreationAuthority::Drop;

    if (contains(fn, "Quest"))
        return RuntimeCreationAuthority::Quest;

    if (contains(fn, "Script"))
        return RuntimeCreationAuthority::Script;

    if (contains(fn, "Exchange") ||
        contains(fn, "Mix")      ||
        contains(fn, "Craft"))
        return RuntimeCreationAuthority::Exchange;

    if (contains(fn, "GM") ||
        contains(fn, "Admin"))
        return RuntimeCreationAuthority::Admin;

    if (contains(fn, "Restore") ||
        contains(fn, "Load"))
        return RuntimeCreationAuthority::Restore;

    if (contains(fn, "Inventory") ||
        contains(fn, "Equipment"))
        return RuntimeCreationAuthority::Inventory;

    if (contains(fn, "Party") ||
        contains(fn, "Group"))
        return RuntimeCreationAuthority::Party;

    if (contains(fn, "Guild"))
        return RuntimeCreationAuthority::Guild;

    if (contains(fn, "Mail") ||
        contains(fn, "Message"))
        return RuntimeCreationAuthority::Mail;

    if (contains(fn, "Pet") ||
        contains(fn, "Companion"))
        return RuntimeCreationAuthority::Pet;

    // =========================================================
    // Weak fallback – nur für echte Runtime-Objekte
    // =========================================================
    if (contains(fn, "Create"))
        return RuntimeCreationAuthority::System;

    return RuntimeCreationAuthority::Unknown;
}
// ---------------- Utility ----------------

bool RuntimeCreationClassifier::contains(
    const std::string& haystack,
    const std::string& needle
)
{
    return haystack.find(needle) != std::string::npos;
}
