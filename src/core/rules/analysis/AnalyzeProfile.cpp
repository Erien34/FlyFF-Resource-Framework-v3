#include "AnalyzeProfile.h"

using namespace data::global;
using namespace data::discovery;
using namespace core::rules::analysis;

// ------------------------------------------------------------
// ZENTRALE PROFILE-DEFINITION
// ------------------------------------------------------------

static const std::vector<AnalyzeProfile> PROFILES =
{
    // --------------------------------------------------------
    // ITEM – Gameplay
    // --------------------------------------------------------
    {
        "Gameplay.Item.Text",
        {
            ClassifyDomain::Text,
            SchematicDomain::Gameplay,
            SchematicTag::Item
        },
        AnalyzeProfile::Target::Text
    },
    {
        "Gameplay.Item.Source",
        {
            ClassifyDomain::Source,
            SchematicDomain::Gameplay,
            SchematicTag::Item
        },
        AnalyzeProfile::Target::Source
    },

    // --------------------------------------------------------
    // WORLD – Gameplay
    // --------------------------------------------------------
    {
        "Gameplay.World.Text",
        {
            ClassifyDomain::Text,
            SchematicDomain::Gameplay,
            SchematicTag::World
        },
        AnalyzeProfile::Target::Text
    },
    {
        "Gameplay.World.Source",
        {
            ClassifyDomain::Source,
            SchematicDomain::Gameplay,
            SchematicTag::World
        },
        AnalyzeProfile::Target::Source
    },

    // --------------------------------------------------------
    // ENGINE – Loader / Runtime
    // --------------------------------------------------------
    {
        "Engine.Loader.Source",
        {
            ClassifyDomain::Source,
            SchematicDomain::Engine,
            std::nullopt
        },
        AnalyzeProfile::Target::Source
    }
};

// ------------------------------------------------------------
// API
// ------------------------------------------------------------

const std::vector<AnalyzeProfile>&
core::rules::analysis::getAnalyzeProfiles()
{
    return PROFILES;
}
