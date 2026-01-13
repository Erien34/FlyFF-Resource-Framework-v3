#pragma once

#include <unordered_map>
#include <string>
#include "data/relations/ItemLoaderRelation.h"

namespace data::global
{

    struct RelationStore
    {
        std::unordered_map<std::string, data::relations::ItemLoaderRelation> itemLoader;

        void clear()
        {
            itemLoader.clear();
        }

        bool empty() const
        {
            return itemLoader.empty();
        }
    };

}
