// KernelInputExtractor.cpp
#include "KernelInputExtractor.h"

#include <cctype>
#include <unordered_map>

using namespace core::analyze::relations;
using namespace data::analysis;

std::string KernelInputExtractor::toLower(std::string s)
{
    for (char& c : s)
        c = (char)std::tolower((unsigned char)c);
    return s;
}

bool KernelInputExtractor::startsWith(const std::string& s, const char* prefix)
{
    const std::string p(prefix);
    return s.size() >= p.size() && s.compare(0, p.size(), p) == 0;
}

bool KernelInputExtractor::containsAny(const std::string& s, std::initializer_list<const char*> keys)
{
    for (auto* k : keys)
        if (s.find(k) != std::string::npos)
            return true;
    return false;
}

// ---------------- Canonical name resolution ----------------
std::string KernelInputExtractor::resolveCanonicalName(
    const std::string& maybeRawOrCanonical,
    const data::global::FunctionIndexStore& index,
    bool allowAliasFallback
    )
{
    // Fast path: already canonical and present
    if (index.functions.find(maybeRawOrCanonical) != index.functions.end())
        return maybeRawOrCanonical;

    if (!allowAliasFallback)
        return maybeRawOrCanonical;

    // Fallback: raw -> canonical alias map
    auto it = index.aliasMap.find(maybeRawOrCanonical);
    if (it != index.aliasMap.end())
        return it->second;

    return maybeRawOrCanonical;
}

// ---------------- Phase classifier (minimal, stabil) ----------------
CreationPhase KernelInputExtractor::classifyPhase(const std::string& fn)
{
    // Initialize / Create
    if (containsAny(fn, { "CreateItem", "CreateItem2", "__CreateItem", "InstantiateItem" }))
        return CreationPhase::Initialize;

    // Integrate / Put / Add
    if (containsAny(fn, { "AddItem", "Insert", "Push", "PutItem", "AddToInventory", "AddToBank" }))
        return CreationPhase::Integrate;

    // Validate
    if (containsAny(fn, { "Check", "Validate", "IsValid", "CanCreate", "CanAdd", "CheckItem" }))
        return CreationPhase::Validate;

    // Input
    if (startsWith(fn, "Load") || startsWith(fn, "Read") ||
        containsAny(fn, { "LoadTxt", "LoadDefine", "LoadProp" }))
        return CreationPhase::Input;

    // Interpret
    if (containsAny(fn, { "Drop", "Reward", "Quest", "Script", "Exchange", "Shopping", "Dialog" }))
        return CreationPhase::Interpret;

    return CreationPhase::Unknown;
}

// ---------------- Tokenizer (nur für Parameter-Fallback) ----------------
static bool isSeparatorChar(char c)
{
    return !(std::isalnum((unsigned char)c) || c == '_');
}

void KernelInputExtractor::tokenize(
    const std::string& s,
    std::vector<std::string>& out,
    int minLen
    )
{
    std::string buf;
    buf.reserve(s.size());

    auto flush = [&]()
    {
        if ((int)buf.size() >= minLen)
            out.push_back(toLower(buf));
        buf.clear();
    };

    for (size_t i = 0; i < s.size(); ++i)
    {
        const char c = s[i];

        if (c == ':' || isSeparatorChar(c) || c == '_')
        {
            flush();
            continue;
        }

        if (!buf.empty())
        {
            char prev = buf.back();
            if (std::islower((unsigned char)prev) && std::isupper((unsigned char)c))
                flush();
        }

        buf.push_back(c);
    }

    flush();
}

// ---------------- Semantic Evidence Rules (v3) ----------------
void KernelInputExtractor::addStructuralEvidence(
    data::relations::RuntimeObjectKind /*kind*/,
    const std::string& fn,
    std::unordered_set<std::string>& outFields
    )
{
    // ---- Ownership / Container ----
    if (containsAny(fn, {
                            "AddTo", "RemoveFrom", "Attach", "Detach",
                            "Bind", "Unbind", "SetOwner", "GetOwner"
                        }))
    {
        outFields.insert("ownerId");
    }

    // ---- Inventory / Equipment ----
    if (containsAny(fn, { "Inventory", "Equip", "Unequip", "Equipment", "Wear", "Unwear" }))
    {
        outFields.insert("ownerId");
        outFields.insert("slotId");
    }

    // ---- Group / Party ----
    if (containsAny(fn, { "Party", "Group", "AddMember", "RemoveMember", "Join", "Leave" }))
    {
        outFields.insert("groupId");
        outFields.insert("memberId");
    }

    // ---- Guild ----
    if (containsAny(fn, { "Guild", "GuildMember", "JoinGuild", "LeaveGuild" }))
    {
        outFields.insert("guildId");
        outFields.insert("memberId");
    }

    // ---- Quest State ----
    if (containsAny(fn, { "QuestState", "UpdateQuest", "SetQuest", "CompleteQuest" }))
    {
        outFields.insert("questId");
        outFields.insert("stateId");
    }

    // ---- Mail / Message ----
    if (containsAny(fn, { "Mail", "Message", "SendMail", "ReceiveMail" }))
    {
        outFields.insert("messageId");
        outFields.insert("senderId");
        outFields.insert("receiverId");
    }

    // ---- Pet / Companion ----
    if (containsAny(fn, { "Pet", "Companion", "SummonPet", "DismissPet" }))
    {
        outFields.insert("petId");
        outFields.insert("ownerId");
    }

    // ---- Persistence Boundary ----
    if (containsAny(fn, { "Save", "Load", "Serialize", "Deserialize", "DB", "Persist" }))
    {
        outFields.insert("persistentId");
    }
}

void KernelInputExtractor::addSemanticEvidence(
    data::relations::RuntimeObjectKind kind,
    const std::string& fn,
    CreationPhase /*phase*/,
    std::unordered_set<std::string>& outFields
    )
{
    using data::relations::RuntimeObjectKind;

    switch (kind)
    {
    case RuntimeObjectKind::Item:
    {
        if (containsAny(fn, {
                                "CreateItem", "CreateItem2", "__CreateItem",
                                "GetItemProp", "GetPropItem", "FindItemProp", "FindPropItem",
                                "LoadPropItem", "LoadItemProp", "LoadJobItem",
                                "PropItem", "ItemProp", "ITEMPROP"
                            }))
        {
            outFields.insert("itemId");
        }

        if (containsAny(fn, {
                                "Count", "Amount", "Quantity", "Stack",
                                "CreateItem2", "SetItemNum", "SetAmount", "AddItem", "RemoveItem"
                            }))
        {
            outFields.insert("count");
        }

        if (containsAny(fn, {
                                "Quest", "__RunQuest", "RunQuest", "BeginQuest", "EndQuest",
                                "QuestReward", "QuestItem", "QuestEnd", "QuestBegin"
                            }))
        {
            outFields.insert("questId");
        }

        if (containsAny(fn, { "Upgrade", "Enchant", "Enhance" }))
            outFields.insert("upgradeLevel");

        if (containsAny(fn, { "Level", "LevelHint", "nLevel" }))
            outFields.insert("levelHint");

        if (containsAny(fn, { "Quality", "Rarity", "Grade" }))
            outFields.insert("quality");

        break;
    }

    case RuntimeObjectKind::World:
    {
        if (containsAny(fn, {
                                "LoadWorld", "LoadMap", "CreateWorld", "InitWorld",
                                "World::Init", "CWorld::Init"
                            }))
        {
            outFields.insert("worldId");
        }

        if (containsAny(fn, { "LoadRegion", "LoadTerrain", "LoadHeight", "LoadLand", "LoadArea" }))
        {
            outFields.insert("regionId");
        }

        if (containsAny(fn, { "LoadSpawn", "SpawnTable", "CreateSpawn", "InitSpawn", "SpawnGroup" }))
        {
            outFields.insert("spawnTableId");
        }

        if (containsAny(fn, { "Time", "Day", "Night", "Phase", "Weather" }))
        {
            outFields.insert("timeContext");
        }

        if (containsAny(fn, { "Channel", "Difficulty", "Instance", "Dungeon" }))
        {
            outFields.insert("difficultyContext");
        }

        break;
    }

    case RuntimeObjectKind::Monster:
    {
        if (containsAny(fn, { "CreateMonster", "SpawnMonster", "Monster", "Mob", "CMover" }))
        {
            outFields.insert("monsterId");
        }

        if (containsAny(fn, { "Drop", "Loot", "DropItem" }))
        {
            outFields.insert("dropTableId");
        }

        if (containsAny(fn, { "Aggro", "Attacker", "SetTarget" }))
        {
            outFields.insert("sourcePlayerId");
        }

        break;
    }

    case RuntimeObjectKind::UI:
    {
        if (containsAny(fn, { "CreateWnd", "CreateWindow", "CWnd::Create", "InitWnd" }))
        {
            outFields.insert("windowId");
        }

        if (containsAny(fn, { "LoadWnd", "LoadUI", "LoadDialog", "LoadLayout" }))
        {
            outFields.insert("layoutId");
        }

        if (containsAny(fn, { "Player", "User", "Client", "CMover" }))
        {
            outFields.insert("ownerId");
        }

        if (containsAny(fn, { "Bind", "SetValue", "UpdateUI", "Refresh" }))
        {
            outFields.insert("stateBinding");
        }

        break;
    }

    case RuntimeObjectKind::Skill:
    {
        if (containsAny(fn, { "Skill", "Cast", "UseSkill", "ApplySkill" }))
            outFields.insert("skillId");

        if (containsAny(fn, { "Level", "SkillLevel" }))
            outFields.insert("skillLevel");

        if (containsAny(fn, { "Target", "Victim" }))
            outFields.insert("targetEntityId");

        if (containsAny(fn, { "Caster", "Source" }))
            outFields.insert("sourceEntityId");

        break;
    }

    case RuntimeObjectKind::Effect:
    {
        if (containsAny(fn, { "Buff", "Effect", "Status" }))
            outFields.insert("effectId");

        if (containsAny(fn, { "Duration", "Time" }))
            outFields.insert("duration");

        if (containsAny(fn, { "Stack" }))
            outFields.insert("stackCount");

        break;
    }

    case RuntimeObjectKind::Player:
    {
        if (containsAny(fn, {
                                "CreatePlayer", "CreateUser", "CreateCharacter",
                                "LoadPlayer", "LoadCharacter", "GetPlayer", "FindPlayer"
                            }))
            outFields.insert("playerId");

        if (containsAny(fn, { "Account", "User", "Login", "Auth" }))
            outFields.insert("accountId");

        if (containsAny(fn, { "Class", "Job", "Profession" }))
            outFields.insert("classId");

        if (containsAny(fn, { "Spawn", "EnterWorld", "StartWorld" }))
            outFields.insert("spawnWorldId");

        break;
    }

    case RuntimeObjectKind::Account:
    {
        if (containsAny(fn, { "Login", "Auth", "Verify", "CheckPassword" }))
            outFields.insert("accountId");

        if (containsAny(fn, { "SelectCharacter", "ListCharacters" }))
            outFields.insert("characterList");

        break;
    }

    default:
        break;
    }
}

// ---------------- Parameter Evidence (fallback) ----------------
void KernelInputExtractor::addParameterEvidence(
    const data::global::FunctionEntry* entry,
    std::unordered_set<std::string>& outFields,
    int minTokenLen
    )
{
    if (!entry)
        return;

    std::vector<std::string> tokens;
    tokens.reserve(32);

    for (const auto& p : entry->signature.parameters)
        tokenize(p, tokens, minTokenLen);

    auto has = [&](std::initializer_list<const char*> keys)
    {
        for (auto* k : keys)
            for (const auto& t : tokens)
                if (t == k) return true;
        return false;
    };

    if (has({ "itemid", "dwitemid", "nitemid", "iditem" }))
        outFields.insert("itemId");

    if (has({ "count", "ncount", "num", "nnum", "amount", "quantity" }))
        outFields.insert("count");

    if (has({ "quest", "questid", "nquest" }))
        outFields.insert("questId");

    if (has({ "npc", "npcid" }))
        outFields.insert("sourceNpcId");

    if (has({ "monster", "mob", "monsterid", "mobid", "attacker" }))
        outFields.insert("sourceMonsterId");

    if (has({ "player", "userid", "playerid", "mover", "client" }))
        outFields.insert("sourcePlayerId");

    if (has({ "random", "rand", "seed" }))
        outFields.insert("randomSeed");

    if (has({ "bind", "bound" }))
        outFields.insert("bindOnCreate");

    if (has({ "serial", "serialnumber" }))
        outFields.insert("serialNumber");
}

// ---------------- Main discovery ----------------
KernelInputDiscoveryReport KernelInputExtractor::discoverKernelInputs(
    data::relations::RuntimeObjectKind kind,
    const std::vector<data::relations::RuntimeCreationFlow>& flows,
    const data::global::FunctionIndexStore& index,
    const KernelInputExtractorConfig& cfg
    )
{
    KernelInputDiscoveryReport report;
    report.totalFlows = (int)flows.size();

    for (const auto& flow : flows)
    {
        std::unordered_set<std::string> seenInThisFlow;

        for (const auto& node : flow.chain)
        {
            // node.function MUST be canonicalName.
            // If not, we attempt alias fallback (raw->canonical).
            const std::string canonicalFn =
                resolveCanonicalName(node.function, index, cfg.allowAliasFallback);

            const CreationPhase phase = classifyPhase(canonicalFn);

            switch (phase)
            {
            case CreationPhase::Initialize: report.lifecycle.insert("created"); break;
            case CreationPhase::Input:      report.lifecycle.insert("loaded"); break;
            case CreationPhase::Integrate:  report.lifecycle.insert("integrated"); break;
            default: break;
            }

            if (cfg.ignoreIntegrate && phase == CreationPhase::Integrate)
                continue;

            std::unordered_set<std::string> fields;

            // 1) semantic evidence (entscheidend)
            addSemanticEvidence(kind, canonicalFn, phase, fields);
            addStructuralEvidence(kind, canonicalFn, fields);

            // 2) parameter evidence (falls vorhanden)
            if (cfg.useSignatureParameters)
            {
                const data::global::FunctionEntry* entry = nullptr;

                auto it = index.functions.find(canonicalFn);
                if (it != index.functions.end())
                    entry = &it->second;

                addParameterEvidence(entry, fields, cfg.minTokenLen);
            }

            // -------- Evidence buchen --------
            for (const auto& field : fields)
            {
                report.allFields.insert(field);

                auto& st = report.fields[field];
                st.totalHits += 1;
                st.phaseHits[phase] += 1;

                if (seenInThisFlow.insert(field).second)
                    st.flowsSeen += 1;
            }

            // -------- stop logic --------
            if (cfg.stopAtInitialize && phase == CreationPhase::Initialize)
            {
                // v3: Initialize kann als Evidence zählen, danach wird gestoppt.
                if (!cfg.includeInitializeEvidence)
                {
                    // Config exists for future strictness; current behavior keeps evidence.
                }
                break;
            }
        }
    }

    // Required/Optional
    for (const auto& [field, st] : report.fields)
    {
        const double coverage =
            (report.totalFlows > 0)
                ? (double)st.flowsSeen / (double)report.totalFlows
                : 0.0;

        if (coverage >= cfg.requiredCoverage)
            report.required.insert(field);
        else
            report.optional.insert(field);
    }

    return report;
}
