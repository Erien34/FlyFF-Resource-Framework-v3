#include "Bootstrap.h"
#include "log/Log.h"
#include "project/ProjectData.h"

#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

namespace core::bootstrap
{

// ------------------------------------------------------------
// Helper: create file only if missing
// ------------------------------------------------------------
static void createFileIfMissing(
    const std::string& path,
    const std::string& content)
{
    if (fs::exists(path))
        return;

    std::ofstream out(path);
    out << content;
}

// ------------------------------------------------------------
// JSON skeletons (INTENTIONALLY EMPTY)
// ------------------------------------------------------------

static const char* EXTENSIONS_JSON = R"json(
{
  "$schema": "https://flyff-framework/schema/extensions.json",

  "meta": {
    "version": 1,
    "description": "Technical file type classification (format-level only)"
  },

  "ignore": [],
  "extensions": {},
  "default": "Unknown"
}
)json";

static const char* DOMAINS_JSON = R"json(
{
  "$schema": "https://flyff-framework/schema/domains.json",

  "meta": {
    "version": 1,
    "description": "Domain declarations (no decisions yet)"
  },

  "domains": {
    "World":  { "status": "undecided" },
    "Item":   { "status": "undecided" },
    "Skill":  { "status": "undecided" },
    "Effect": { "status": "undecided" },
    "UI":     { "status": "undecided" },
    "Engine": { "status": "undecided" }
  }
}

)json";

static const char* SCHEMATIC_DOMAINS_JSON = R"json(
{
  "$schema": "https://flyff-framework/schema/schematic-domains.json",

  "meta": {
    "version": 1,
    "description": "Schematic domain heuristics (orientation only, non-binding)"
  },

  "domains": {
    "Gameplay": {
      "keywords": [],
      "tags": {}
    },
    "UI": {
      "keywords": [],
      "tags": {}
    },
    "Engine": {
      "keywords": [],
      "tags": {}
    }
  }
}
)json";

static const char* RULES_JSON = R"json(
{
  "meta": {
    "version": 1,
    "description": "Discovery rules (tech-kind mapping). Manual-first, but seeded with safe defaults"
  },

  "rules": [
    {
      "id": "ignore-executables",
      "match": { "extension": ["exe", "dll", "lib"] },
      "set": { "techKind": "Ignore" }
    },
    {
      "id": "ignore-ide-build",
      "match": { "extension": ["sln", "vcproj", "vcxproj", "dsp", "vs", "vsh", "vsidx", "ipch"] },
      "set": { "techKind": "Ignore" }
    },
    {
      "id": "ignore-archives",
      "match": { "extension": ["zip", "res"] },
      "set": { "techKind": "Ignore" }
    },
    {
      "id": "ignore-temp-meta",
      "match": { "extension": ["bak", "bat", "log", "lock", "manifest", "prj"] },
      "set": { "techKind": "Ignore" }
    },
    {
      "id": "image",
      "match": { "extension": ["bmp", "dds", "tga", "png", "jpg", "jpeg"] },
      "set": { "techKind": "Image" }
    },
    {
      "id": "audio",
      "match": { "extension": ["bgm", "ogg", "wav", "mp3"] },
      "set": { "techKind": "Audio" }
    },
    {
      "id": "animation",
      "match": { "extension": ["ani", "sfx"] },
      "set": { "techKind": "Animation" }
    },
    {
      "id": "text-data",
      "match": { "extension": ["txt", "json", "cfg", "ini", "csv", "tsv", "def", "des", "xml", "md", "lua", "h", "hpp", "c", "cpp", "inc"] },
      "set": { "techKind": "Text" }
    },
    {
      "id": "world-text",
      "match": { "extension": ["wld", "rgn"] },
      "set": { "techKind": "Text" }
    },
    {
      "id": "world-binary",
      "match": { "extension": ["lnd"] },
      "set": { "techKind": "Binary" }
    },
    {
      "id": "model",
      "match": { "extension": ["o3d", "chr", "obj", "fbx", "dae"] },
      "set": { "techKind": "Model" }
    }
  ]
}
)json";

static const char* PLAYERMANIFEST_JSON = R"json(
{
  "schemaVersion": 1,
  "kind": "Player",
  "status": "canonical",
  "role": "runtime_upper_bound",

  "identity": {
    "playerId": {
      "required": true,
      "persistent": true
    },
    "accountId": {
      "required": true,
      "persistent": true
    },
    "runtimeSessionId": {
      "required": true,
      "persistent": false
    }
  },

  "lifecycle": {
    "states": [
      "Created",
      "Initialized",
      "Active",
      "Suspended",
      "Destroyed"
    ],
    "transitions": [
      { "from": "Created",     "to": "Initialized" },
      { "from": "Initialized", "to": "Active" },
      { "from": "Active",      "to": "Suspended" },
      { "from": "Suspended",   "to": "Active" },
      { "from": "Active",      "to": "Destroyed" },
      { "from": "Suspended",   "to": "Destroyed" }
    ]
  },

  "runtimeState": {
    "movement": [
      "position",
      "rotation",
      "velocity",
      "movementIntent",
      "flightIntent"
    ],
    "combat": [
      "hp",
      "mp",
      "stamina",
      "combatState",
      "aggroState"
    ],
    "effects": [
      "buffs",
      "debuffs",
      "cooldowns"
    ],
    "visibility": [
      "visible",
      "targetable"
    ]
  },

  "persistentState": {
    "characterData": [
      "level",
      "exp",
      "classId",
      "stats"
    ],
    "progression": [
      "skills",
      "talents",
      "achievements"
    ],
    "inventory": [
      "items",
      "equipment"
    ],
    "quests": [
      "questStates"
    ]
  },

  "attachments": {
    "inventoryRef": {},
    "equipmentRef": {},
    "skillTreeRef": {},
    "questLogRef": {},
    "petRefs": {}
  },

  "context": {
    "world": [
      "worldId",
      "worldType"
    ],
    "scene": [
      "sceneId"
    ],
    "area": [
      "areaId"
    ],
    "zones": [
      "activeZones",
      "zoneFlags"
    ]
  },

  "authority": {
    "levels": [
      "Player",
      "GM",
      "Admin",
      "Owner"
    ],
    "overrides": [
      "ignoreMovementRules",
      "ignoreCombatRules",
      "ignoreZoneRules"
    ]
  },

  "replication": {
    "public": [
      "position",
      "animation",
      "visibleState"
    ],
    "private": [
      "hp",
      "mp",
      "buffs"
    ],
    "ownerOnly": [
      "inventory",
      "quests",
      "skills"
    ],
    "hidden": [
      "authorityFlags",
      "internalState"
    ]
  },

  "hardRules": [
    "no_pvp_in_town_zones",
    "single_active_player_per_account",
    "persistent_state_must_not_modify_runtime_logic"
  ]
}
)json";

// ------------------------------------------------------------
// Main Bootstrap Entry
// ------------------------------------------------------------
void Bootstrap::run(ProjectData& project)
{
    core::Log::info("[Bootstrap] Initializing project structure");

    // ---- base folders ----
    fs::create_directories(project.logPath);
    fs::create_directories(project.assetCachePath);
    fs::create_directories(project.pluginPath);

    // ---- data folders ----
    fs::create_directories(project.internalDataPath);
    fs::create_directories(project.manifestPath);
    fs::create_directories(project.classifyPath);

    // ---- classify json skeletons ----
    createFileIfMissing(project.extensionsJsonPath, EXTENSIONS_JSON);
    createFileIfMissing(project.domainsJsonPath,    DOMAINS_JSON);
    createFileIfMissing(project.schematicDomainsJsonPath, SCHEMATIC_DOMAINS_JSON);
    createFileIfMissing(project.rulesJsonPath,      RULES_JSON);
    createFileIfMissing(project.playerManifestJsonPath, PLAYERMANIFEST_JSON);

    core::Log::info("[Bootstrap] Done");
}

} // namespace core::bootstrap
