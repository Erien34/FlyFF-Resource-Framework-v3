#pragma once
#include <vector>
#include "data/discovery/SchematicDomain.h"

namespace data::discovery
{
    struct SchematicClassification
    {
        std::vector<SchematicDomain> domains;
        std::vector<SchematicTag> tags;
    };
}
