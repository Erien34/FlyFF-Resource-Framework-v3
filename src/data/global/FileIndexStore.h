#pragma once

#include <vector>
#include <string>

namespace data::global
{

enum class FileOrigin
{
    Unknown,
    Client,
    Resource,
    Source
};

enum class TechKind
{
    Unknown = 0,
    Text,
    Binary,
    Image,
    Audio,
    Model,
    Ignore
};

struct FileEntry
{
    std::string absolutePath;
    std::string extension;
    FileOrigin  origin = FileOrigin::Unknown;
    std::int64_t lastWriteTime = 0;
};

struct FileIndexStore
{
    std::vector<FileEntry> files;
};

} // namespace data::global
