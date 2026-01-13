#include "Helper.h"
#include "log/Log.h"
#include <algorithm>
#include "json.hpp"
#include <fstream>
#include <algorithm>

namespace core::helper
{
    using data::global::TechKind;

    std::string techKindToString(TechKind kind)
    {
        switch (kind)
        {
        case TechKind::Text:      return "Text";
        case TechKind::Image:     return "Image";
        case TechKind::Audio:     return "Audio";
        case TechKind::Model:     return "Model";
        case TechKind::Binary:    return "Binary";
        case TechKind::Ignore:    return "Ignore";
        default:                  return "Unknown";
        }
    }

    TechKind techKindFromString(const std::string& str)
    {
        if (str == "Text")      return TechKind::Text;
        if (str == "Image")     return TechKind::Image;
        if (str == "Audio")     return TechKind::Audio;
        if (str == "Model")     return TechKind::Model;
        if (str == "Binary")    return TechKind::Binary;
        if (str == "Ignore")    return TechKind::Ignore;
        return TechKind::Unknown;
    }

    std::string normalizeExtension(std::string ext)
    {
        if (!ext.empty() && ext[0] == '.')
            ext.erase(0, 1);

        std::transform(ext.begin(), ext.end(), ext.begin(),
                       [](unsigned char c){ return std::tolower(c); });

        return ext;
    }

    TechKind parseTechKind(const std::string& kind)
    {
        using data::global::TechKind;

        if (kind == "Ignore")       return TechKind::Ignore;
        if (kind == "Image")        return TechKind::Image;
        if (kind == "Text")         return TechKind::Text;
        if (kind == "Binary")       return TechKind::Binary;
        if (kind == "Audio")        return TechKind::Audio;
        if (kind == "Model")        return TechKind::Model;
        return TechKind::Unknown;
    }

    std::unordered_map<std::string, TechKind>
    loadExtensionKindMap(const std::string& path)
    {
        std::unordered_map<std::string, TechKind> result;

        try
        {
            std::ifstream in(path);
            if (!in.is_open())
            {
                core::Log::error("[Helper] Failed to open extensions.json");
                return result;
            }

            nlohmann::json doc;
            in >> doc;

            if (!doc.contains("extensions") || !doc["extensions"].is_object())
            {
                core::Log::error("[Helper] extensions missing or invalid");
                return result;
            }

            for (auto it = doc["extensions"].begin();
                 it != doc["extensions"].end(); ++it)
            {
                if (!it.value().is_object())
                    continue;

                const std::string ext =
                    normalizeExtension(it.key());

                const std::string kindStr =
                    it.value().value("kind", "Unknown");

                result[ext] = parseTechKind(kindStr);
            }
        }
        catch (const std::exception& e)
        {
            core::Log::error(
                std::string("[Helper] extensions.json exception: ") + e.what()
                );
        }
        catch (...)
        {
            core::Log::error("[Helper] UNKNOWN exception while loading extensions");
        }

        return result;
    }

    bool writeJsonAtomic(const std::string& path, const nlohmann::json& j)
    {
        namespace fs = std::filesystem;

        try
        {
            const fs::path p(path);
            const fs::path tmp = p.string() + ".tmp";

            {
                std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
                if (!out.is_open())
                {
                    core::Log::error("[JsonIO] Failed to open temp file for writing: " + tmp.string());
                    return false;
                }
                out << j.dump(2);
                out.flush();
            }

            std::error_code ec;
            fs::rename(tmp, p, ec);
            if (ec)
            {
                // Windows: rename over existing can fail; do replace sequence
                fs::remove(p, ec);
                ec.clear();
                fs::rename(tmp, p, ec);
                if (ec)
                {
                    core::Log::error("[JsonIO] Failed to move temp into place: " + ec.message());
                    return false;
                }
            }

            return true;
        }
        catch (const std::exception& e)
        {
            core::Log::error(std::string("[JsonIO] Exception while writing: ") + e.what());
            return false;
        }
    }

}
