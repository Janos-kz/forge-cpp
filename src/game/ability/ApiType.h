#pragma once

#include <string>

namespace forge {

// Effect types - maps to forge.game.ability.ApiType
// Currently defined: the most common/important ones
// Full list has 218 values; we add them as needed
enum class ApiType : uint16_t {
    // Card/Token creation
    Token = 0,
    CopyPermanent = 1,
    Clone = 2,
    MakeCard = 3,
    PermanentCreature = 4,
    PermanentNoncreature = 5,

    // Zone changes
    ChangeZone = 6,
    ChangeZoneAll = 7,
    Destroy = 8,
    DestroyAll = 9,

    // Drawing/digging
    Draw = 10,
    Dig = 11,
    DigMultiple = 12,
    Mill = 13,
    Scry = 14,
    Reveal = 15,
    RevealHand = 16,
    PeekAndReveal = 17,
    LookAt = 18,

    // Damage
    DealDamage = 19,
    DamageAll = 20,
    EachDamage = 21,
    Fight = 22,
    LoseLife = 23,
    DrainMana = 24,
    GainLife = 25,
    SetLife = 26,
    PreventDamage = 27,
    Poison = 28,
    DamageYou = 29,

    // Counters
    AddCounter = 30,
    AddOrRemoveCounter = 31,
    PutCounter = 32,
    PutCounterAll = 33,
    RemoveCounter = 34,
    RemoveCounterAll = 35,
    MoveCounter = 36,
    MultiplyCounter = 37,
    Proliferate = 38,

    // P/T manipulation
    Pump = 39,
    PumpAll = 40,
    SetState = 41,
    ExchangePower = 42,
    Regenerate = 43,

    // Control
    GainControl = 44,
    GainControlVariant = 45,
    ExchangeControl = 46,
    Tap = 47,
    TapAll = 48,
    Untap = 49,
    UntapAll = 50,

    // Targets/choices
    ChooseColor = 51,
    ChooseType = 52,
    ChooseNumber = 53,
    ChoosePlayer = 54,
    ChooseCard = 55,
    ChooseSource = 56,
    ChooseDirection = 57,
    ChooseEvenOdd = 58,
    FlipCoin = 59,
    RollDice = 60,

    // Protection/indirect
    Protection = 61,
    ProtectionAll = 62,
    Fog = 63,
    Debuff = 64,

    // State
    BecomeMonarch = 65,
    TakeInitiative = 66,
    GainOwnership = 67,
    Goad = 68,
    Explore = 69,
    Investigate = 70,
    Surveil = 71,
    DayTime = 72,
    Phase = 73,
    SkipPhase = 74,
    SkipTurn = 75,
    AddTurn = 76,
    Planeswalk = 77,
    EndTurn = 78,
    EndCombatPhase = 79,

    // Modal
    Charm = 80,

    // Combat
    Block = 81,
    MustBlock = 82,

    // Costs as effects
    Sacrifice = 83,
    SacrificeAll = 84,
    Discard = 85,
    Exile = 86,
    Return = 87,

    // Misc
    Effect = 88,
    Repeat = 89,
    Shuffle = 90,
    ReorderZone = 91,
    Attach = 92,
    Encode = 93,
    Learn = 94,
    Discover = 95,
    Seek = 96,
    Manifest = 97,
    Cloak = 98,
    Incubate = 99,
    Meld = 100,
    Mutate = 101,
    RollPlanarDice = 102,
    AssembleContraption = 103,
    OpenAttraction = 104,
    ClassLevelUp = 105,
    Venture = 106,

    // Win/lose
    WinsGame = 107,
    LosesGame = 108,
    ExchangeLife = 109,

    // Mana
    Mana = 110,

    // Special
    AddPhase = 111,
    DelayedTrigger = 112,
    ImmediateTrigger = 113,
    StoreSVar = 114,
    RepeatEach = 115,

    BlankLine = 200,
    InternalIgnoreEffect = 201,
    AbilityActivated = 202,

    COUNT = 203
};

constexpr int NUM_API_TYPES = static_cast<int>(ApiType::COUNT);

inline const char* apiTypeToString(ApiType t) {
    switch (t) {
        case ApiType::Token: return "Token";
        case ApiType::CopyPermanent: return "CopyPermanent";
        case ApiType::Clone: return "Clone";
        case ApiType::MakeCard: return "MakeCard";
        case ApiType::PermanentCreature: return "PermanentCreature";
        case ApiType::PermanentNoncreature: return "PermanentNoncreature";
        case ApiType::ChangeZone: return "ChangeZone";
        case ApiType::ChangeZoneAll: return "ChangeZoneAll";
        case ApiType::Destroy: return "Destroy";
        case ApiType::DestroyAll: return "DestroyAll";
        case ApiType::Draw: return "Draw";
        case ApiType::Dig: return "Dig";
        case ApiType::DigMultiple: return "DigMultiple";
        case ApiType::Mill: return "Mill";
        case ApiType::Scry: return "Scry";
        case ApiType::Reveal: return "Reveal";
        case ApiType::RevealHand: return "RevealHand";
        case ApiType::PeekAndReveal: return "PeekAndReveal";
        case ApiType::LookAt: return "LookAt";
        case ApiType::DealDamage: return "DealDamage";
        case ApiType::DamageAll: return "DamageAll";
        case ApiType::EachDamage: return "EachDamage";
        case ApiType::Fight: return "Fight";
        case ApiType::LoseLife: return "LoseLife";
        case ApiType::DrainMana: return "DrainMana";
        case ApiType::GainLife: return "GainLife";
        case ApiType::SetLife: return "SetLife";
        case ApiType::PreventDamage: return "PreventDamage";
        case ApiType::Poison: return "Poison";
        case ApiType::DamageYou: return "DamageYou";
        case ApiType::AddCounter: return "AddCounter";
        case ApiType::AddOrRemoveCounter: return "AddOrRemoveCounter";
        case ApiType::PutCounter: return "PutCounter";
        case ApiType::PutCounterAll: return "PutCounterAll";
        case ApiType::RemoveCounter: return "RemoveCounter";
        case ApiType::RemoveCounterAll: return "RemoveCounterAll";
        case ApiType::MoveCounter: return "MoveCounter";
        case ApiType::MultiplyCounter: return "MultiplyCounter";
        case ApiType::Proliferate: return "Proliferate";
        case ApiType::Pump: return "Pump";
        case ApiType::PumpAll: return "PumpAll";
        case ApiType::SetState: return "SetState";
        case ApiType::ExchangePower: return "ExchangePower";
        case ApiType::Regenerate: return "Regenerate";
        case ApiType::GainControl: return "GainControl";
        case ApiType::GainControlVariant: return "GainControlVariant";
        case ApiType::ExchangeControl: return "ExchangeControl";
        case ApiType::Tap: return "Tap";
        case ApiType::TapAll: return "TapAll";
        case ApiType::Untap: return "Untap";
        case ApiType::UntapAll: return "UntapAll";
        case ApiType::ChooseColor: return "ChooseColor";
        case ApiType::ChooseType: return "ChooseType";
        case ApiType::ChooseNumber: return "ChooseNumber";
        case ApiType::ChoosePlayer: return "ChoosePlayer";
        case ApiType::ChooseCard: return "ChooseCard";
        case ApiType::ChooseSource: return "ChooseSource";
        case ApiType::ChooseDirection: return "ChooseDirection";
        case ApiType::ChooseEvenOdd: return "ChooseEvenOdd";
        case ApiType::FlipCoin: return "FlipCoin";
        case ApiType::RollDice: return "RollDice";
        case ApiType::Protection: return "Protection";
        case ApiType::ProtectionAll: return "ProtectionAll";
        case ApiType::Fog: return "Fog";
        case ApiType::Debuff: return "Debuff";
        case ApiType::BecomeMonarch: return "BecomeMonarch";
        case ApiType::TakeInitiative: return "TakeInitiative";
        case ApiType::GainOwnership: return "GainOwnership";
        case ApiType::Goad: return "Goad";
        case ApiType::Explore: return "Explore";
        case ApiType::Investigate: return "Investigate";
        case ApiType::Surveil: return "Surveil";
        case ApiType::DayTime: return "DayTime";
        case ApiType::Phase: return "Phase";
        case ApiType::SkipPhase: return "SkipPhase";
        case ApiType::SkipTurn: return "SkipTurn";
        case ApiType::AddTurn: return "AddTurn";
        case ApiType::Planeswalk: return "Planeswalk";
        case ApiType::EndTurn: return "EndTurn";
        case ApiType::EndCombatPhase: return "EndCombatPhase";
        case ApiType::Charm: return "Charm";
        case ApiType::Block: return "Block";
        case ApiType::MustBlock: return "MustBlock";
        case ApiType::Sacrifice: return "Sacrifice";
        case ApiType::SacrificeAll: return "SacrificeAll";
        case ApiType::Discard: return "Discard";
        case ApiType::Exile: return "Exile";
        case ApiType::Return: return "Return";
        case ApiType::Effect: return "Effect";
        case ApiType::Repeat: return "Repeat";
        case ApiType::Shuffle: return "Shuffle";
        case ApiType::ReorderZone: return "ReorderZone";
        case ApiType::Attach: return "Attach";
        case ApiType::Encode: return "Encode";
        case ApiType::Learn: return "Learn";
        case ApiType::Discover: return "Discover";
        case ApiType::Seek: return "Seek";
        case ApiType::Manifest: return "Manifest";
        case ApiType::Cloak: return "Cloak";
        case ApiType::Incubate: return "Incubate";
        case ApiType::Meld: return "Meld";
        case ApiType::Mutate: return "Mutate";
        case ApiType::RollPlanarDice: return "RollPlanarDice";
        case ApiType::AssembleContraption: return "AssembleContraption";
        case ApiType::OpenAttraction: return "OpenAttraction";
        case ApiType::ClassLevelUp: return "ClassLevelUp";
        case ApiType::Venture: return "Venture";
        case ApiType::WinsGame: return "WinsGame";
        case ApiType::LosesGame: return "LosesGame";
        case ApiType::ExchangeLife: return "ExchangeLife";
        case ApiType::Mana: return "Mana";
        case ApiType::AddPhase: return "AddPhase";
        case ApiType::DelayedTrigger: return "DelayedTrigger";
        case ApiType::ImmediateTrigger: return "ImmediateTrigger";
        case ApiType::StoreSVar: return "StoreSVar";
        case ApiType::RepeatEach: return "RepeatEach";
        case ApiType::BlankLine: return "BlankLine";
        case ApiType::InternalIgnoreEffect: return "InternalIgnoreEffect";
        case ApiType::AbilityActivated: return "AbilityActivated";
        default: return "Unknown";
    }
}

// Parse ApiType from card script string (e.g., "SP$" prefix)
ApiType parseApiType(const std::string& s);

} // namespace forge
