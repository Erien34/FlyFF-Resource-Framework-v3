#pragma once

#include <unordered_map>
#include <string>

#include "data/global/TextDocument.h"

namespace data::global
{

struct TextStore
{
    // key = absolutePath
    std::unordered_map<std::string, TextDocument> documents;

    void clear()
    {
        documents.clear();
    }
};

}
