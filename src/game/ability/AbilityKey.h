#pragma once

#include <string>
#include <unordered_map>
#include <variant>
#include <any>

namespace forge {

// Forward declarations
class Card;
class Player;
class SpellAbility;
class GameEntity;

// AbilityKey: type-safe keys for trigger/effect parameter maps
// Maps to forge.game.ability.AbilityKey
// Used throughout the trigger system to pass event context
enum class AbilityKey {
    // Card identity
    Card,
    CardState,
    CardLKI,
    NewCard,
    Cards,
    CardsFiltered,
    Object,
    Objects,

    // Player identity
    Player,
    Activator,
    AttackingPlayer,
    DefendingPlayer,
    OriginalController,

    // Combat
    Attacker,
    Attackers,
    OtherAttackers,
    Attacked,
    AttackedTarget,
    Defender,
    Defenders,
    OriginalDefender,
    Blocker,
    Blockers,
    Fighter,
    Fighters,
    Crew,

    // Damage
    DamageAmount,
    DamageMap,
    DamageSource,
    DamageSources,
    DamageTarget,
    DamageTargets,
    IsCombat,
    IsCombatDamage,
    IsDamage,
    NoPreventDamage,
    PreventedAmount,

    // Counters
    CounterAmount,
    CounterNum,
    CounterType,
    NewCounterAmount,

    // Mana/Life
    Mana,
    AbilityMana,
    LifeAmount,
    LifeGained,
    PayingMana,
    Produced,

    // Zones
    Origin,
    Destination,
    LastStateBattlefield,
    LastStateGraveyard,

    // Spell abilities
    SpellAbility,
    SourceSA,
    StackSa,
    SpellAbilityTargets,
    CostStack,

    // Targeting
    Target,
    Targets,
    AttachSource,
    AttachTarget,
    Affected,

    // Tokens
    Token,
    TokenNum,

    // Replacement
    ReplacementEffect,
    ReplacementResult,
    ReplacementResultMap,
    NaturalResult,

    // Misc
    Phase,
    ExtraTurn,
    Fizzle,
    Result,
    Num,
    Number,
    Mode,
    Cause,
    Causer,
    Regeneration,
    RoomName,
    Scheme,
    Sides,
    ScryNum,
    ScryBottom,
    SurveilNum,

    // Internal
    InternalTriggerTable,
    SimultaneousETB,

    // Count
    COUNT
};

constexpr int NUM_ABILITY_KEYS = static_cast<int>(AbilityKey::COUNT);

// Key-to-string mapping for serialization/debugging
inline const char* abilityKeyToString(AbilityKey key) {
    switch (key) {
        case AbilityKey::Card: return "Card";
        case AbilityKey::CardState: return "CardState";
        case AbilityKey::CardLKI: return "CardLKI";
        case AbilityKey::NewCard: return "NewCard";
        case AbilityKey::Cards: return "Cards";
        case AbilityKey::CardsFiltered: return "CardsFiltered";
        case AbilityKey::Object: return "Object";
        case AbilityKey::Objects: return "Objects";
        case AbilityKey::Player: return "Player";
        case AbilityKey::Activator: return "Activator";
        case AbilityKey::AttackingPlayer: return "AttackingPlayer";
        case AbilityKey::DefendingPlayer: return "DefendingPlayer";
        case AbilityKey::OriginalController: return "OriginalController";
        case AbilityKey::Attacker: return "Attacker";
        case AbilityKey::Attackers: return "Attackers";
        case AbilityKey::OtherAttackers: return "OtherAttackers";
        case AbilityKey::Attacked: return "Attacked";
        case AbilityKey::AttackedTarget: return "AttackedTarget";
        case AbilityKey::Defender: return "Defender";
        case AbilityKey::Defenders: return "Defenders";
        case AbilityKey::OriginalDefender: return "OriginalDefender";
        case AbilityKey::Blocker: return "Blocker";
        case AbilityKey::Blockers: return "Blockers";
        case AbilityKey::Fighter: return "Fighter";
        case AbilityKey::Fighters: return "Fighters";
        case AbilityKey::Crew: return "Crew";
        case AbilityKey::DamageAmount: return "DamageAmount";
        case AbilityKey::DamageMap: return "DamageMap";
        case AbilityKey::DamageSource: return "DamageSource";
        case AbilityKey::DamageSources: return "DamageSources";
        case AbilityKey::DamageTarget: return "DamageTarget";
        case AbilityKey::DamageTargets: return "DamageTargets";
        case AbilityKey::IsCombat: return "IsCombat";
        case AbilityKey::IsCombatDamage: return "IsCombatDamage";
        case AbilityKey::IsDamage: return "IsDamage";
        case AbilityKey::NoPreventDamage: return "NoPreventDamage";
        case AbilityKey::PreventedAmount: return "PreventedAmount";
        case AbilityKey::CounterAmount: return "CounterAmount";
        case AbilityKey::CounterNum: return "CounterNum";
        case AbilityKey::CounterType: return "CounterType";
        case AbilityKey::NewCounterAmount: return "NewCounterAmount";
        case AbilityKey::Mana: return "Mana";
        case AbilityKey::AbilityMana: return "AbilityMana";
        case AbilityKey::LifeAmount: return "LifeAmount";
        case AbilityKey::LifeGained: return "LifeGained";
        case AbilityKey::PayingMana: return "PayingMana";
        case AbilityKey::Produced: return "Produced";
        case AbilityKey::Origin: return "Origin";
        case AbilityKey::Destination: return "Destination";
        case AbilityKey::LastStateBattlefield: return "LastStateBattlefield";
        case AbilityKey::LastStateGraveyard: return "LastStateGraveyard";
        case AbilityKey::SpellAbility: return "SpellAbility";
        case AbilityKey::SourceSA: return "SourceSA";
        case AbilityKey::StackSa: return "StackSa";
        case AbilityKey::SpellAbilityTargets: return "SpellAbilityTargets";
        case AbilityKey::CostStack: return "CostStack";
        case AbilityKey::Target: return "Target";
        case AbilityKey::Targets: return "Targets";
        case AbilityKey::AttachSource: return "AttachSource";
        case AbilityKey::AttachTarget: return "AttachTarget";
        case AbilityKey::Affected: return "Affected";
        case AbilityKey::Token: return "Token";
        case AbilityKey::TokenNum: return "TokenNum";
        case AbilityKey::ReplacementEffect: return "ReplacementEffect";
        case AbilityKey::ReplacementResult: return "ReplacementResult";
        case AbilityKey::ReplacementResultMap: return "ReplacementResultMap";
        case AbilityKey::NaturalResult: return "NaturalResult";
        case AbilityKey::Phase: return "Phase";
        case AbilityKey::ExtraTurn: return "ExtraTurn";
        case AbilityKey::Fizzle: return "Fizzle";
        case AbilityKey::Result: return "Result";
        case AbilityKey::Num: return "Num";
        case AbilityKey::Number: return "Number";
        case AbilityKey::Mode: return "Mode";
        case AbilityKey::Cause: return "Cause";
        case AbilityKey::Causer: return "Causer";
        case AbilityKey::Regeneration: return "Regeneration";
        case AbilityKey::RoomName: return "RoomName";
        case AbilityKey::Scheme: return "Scheme";
        case AbilityKey::Sides: return "Sides";
        case AbilityKey::ScryNum: return "ScryNum";
        case AbilityKey::ScryBottom: return "ScryBottom";
        case AbilityKey::SurveilNum: return "SurveilNum";
        case AbilityKey::InternalTriggerTable: return "InternalTriggerTable";
        case AbilityKey::SimultaneousETB: return "SimultaneousETB";
        default: return "Unknown";
    }
}

// Hash for AbilityKey to use in unordered_map
struct AbilityKeyHash {
    std::size_t operator()(AbilityKey k) const noexcept {
        return static_cast<std::size_t>(k);
    }
};

// Parameter map type used throughout the trigger/effect system
// Values are std::any to hold heterogeneous types (Card*, Player*, int, string, etc.)
using RunParams = std::unordered_map<AbilityKey, std::any, AbilityKeyHash>;

} // namespace forge
