#pragma once

#include <vector>

#include "data/global/LoadedFile.h"

namespace data::global
{

struct LoadStore
{
    std::vector<LoadedFile> files;

    void clear()
    {
        files.clear();
    }

    bool empty() const
    {
        return files.empty();
    }

    std::size_t size() const
    {
        return files.size();
    }

    // 🔑 Lookup über source/text ClassifiedFile
    LoadedFile* findByPath(const std::string& absolutePath)
    {
        for (auto& f : files)
        {
            if (f.source.entry.absolutePath == absolutePath ||
                f.text.entry.absolutePath   == absolutePath)
            {
                return &f;
            }
        }
        return nullptr;
    }

    const LoadedFile* findByPath(const std::string& absolutePath) const
    {
        for (const auto& f : files)
        {
            if (f.source.entry.absolutePath == absolutePath ||
                f.text.entry.absolutePath   == absolutePath)
            {
                return &f;
            }
        }
        return nullptr;
    }
};

}
