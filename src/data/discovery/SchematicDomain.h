#pragma once
#include <string>

namespace data::discovery
{
    enum class SchematicDomain
    {
        Gameplay,
        UI,
        Engine,
        Audio,
        Network,
        Social,
        Unknown
    };

    enum class SchematicTag
    {
        World,
        Item,
        Skill,
        Effect,
        Quest,

        UI,
        HUD,
        Menu,

        Render,
        Sound,
        Input,

        Unknown
    };

    // helpers (optional)
    inline const char* toString(SchematicDomain d)
    {
        switch (d)
        {
        case SchematicDomain::Gameplay: return "Gameplay";
        case SchematicDomain::UI:       return "UI";
        case SchematicDomain::Engine:   return "Engine";
        case SchematicDomain::Audio:    return "Audio";
        case SchematicDomain::Network:  return "Network";
        case SchematicDomain::Social:   return "Social";
        default:                        return "Unknown";
        }
    }

    inline const char* toString(SchematicTag t)
    {
        switch (t)
        {
        case SchematicTag::World:  return "World";
        case SchematicTag::Item:   return "Item";
        case SchematicTag::Skill:  return "Skill";
        case SchematicTag::Effect: return "Effect";
        case SchematicTag::Quest:  return "Quest";
        case SchematicTag::UI:     return "UI";
        case SchematicTag::HUD:    return "HUD";
        case SchematicTag::Menu:   return "Menu";
        case SchematicTag::Render: return "Render";
        case SchematicTag::Sound:  return "Sound";
        case SchematicTag::Input:  return "Input";
        default:                   return "Unknown";
        }
    }
}
