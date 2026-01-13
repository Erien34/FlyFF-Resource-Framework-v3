#pragma once

#include <string>
#include <vector>

#include "data/global/FileIndexStore.h"

namespace core::rules
{

// Minimal rule model for phase Discovery: extension -> TechKind.
// (Future phases can extend this struct, but keep this stable.)
struct Rule
{
    struct Match
    {
        // Extensions WITHOUT dot, lower-case ("dds", "o3d", ...)
        std::vector<std::string> extensions;
    } match;

    struct Set
    {
        data::global::TechKind techKind = data::global::TechKind::Unknown;
    } set;

    std::string id;
};

} // namespace core::rules
