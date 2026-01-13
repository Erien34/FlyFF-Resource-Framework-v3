#include "core/manifest/ManifestBuilder.h"

using namespace core::manifest;
using data::manifest::ManifestDocument;

PlayerManifest ManifestBuilder::build(const ManifestDocument& doc)
{
    PlayerManifest pm;

    // ------------------------------------------------------------
    // Meta (ONLY what ManifestDocument actually exposes)
    // ------------------------------------------------------------
    pm.schemaVersion = doc.schemaVersion;
    pm.kind          = doc.kind;

    // ------------------------------------------------------------
    // Identity
    // ------------------------------------------------------------
    if (doc.raw.contains("identity") && doc.raw["identity"].is_object())
    {
        const auto& ident = doc.raw["identity"];

        for (auto it = ident.begin(); it != ident.end(); ++it)
        {
            const std::string fieldName = it.key();
            const auto& fieldJson = it.value();

            ManifestField field;

            if (fieldJson.contains("required"))
                field.required = fieldJson["required"].get<bool>();

            if (fieldJson.contains("persistent"))
                field.persistent = fieldJson["persistent"].get<bool>();

            pm.identity.emplace(fieldName, std::move(field));
        }
    }

    return pm;
}
