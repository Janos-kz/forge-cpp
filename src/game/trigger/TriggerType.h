#pragma once

#include <string>

namespace forge {

// TriggerType: the event type that a Trigger responds to
// Maps to forge.game.trigger.TriggerType
// 145 trigger types covering all MTG triggered ability events
enum class TriggerType : uint16_t {
    // Zone change triggers
    ChangesZone = 0,
    ChangesZoneAll = 1,

    // Spell/ability cast/resolve
    SpellCast = 2,
    SpellAbilityCast = 3,
    SpellAbilityCopy = 4,
    SpellCopy = 5,
    SpellCastOrCopy = 6,
    AbilityCast = 7,
    AbilityResolves = 8,
    AbilityTriggered = 9,
    Countered = 10,

    // Combat
    Attacks = 11,
    AttackersDeclared = 12,
    AttackersDeclaredOneTarget = 13,
    AttackerBlocked = 14,
    AttackerBlockedOnce = 15,
    AttackerBlockedByCreature = 16,
    AttackerUnblocked = 17,
    AttackerUnblockedOnce = 18,
    Blocks = 19,
    BlockersDeclared = 20,

    // Damage
    DamageDone = 21,
    DamageDoneOnce = 22,
    DamageDoneOnceByController = 23,
    DamageAll = 24,
    DamageDealtOnce = 25,
    DamagePreventedOnce = 26,
    ExcessDamage = 27,
    ExcessDamageAll = 28,

    // Life
    LifeGained = 29,
    LifeLost = 30,
    LifeLostAll = 31,
    PayLife = 32,
    LosesGame = 33,

    // Counters
    CounterAdded = 34,
    CounterAddedOnce = 35,
    CounterRemoved = 36,
    CounterRemovedOnce = 37,
    CounterAddedAll = 38,
    CounterPlayerAddedAll = 39,
    CounterTypeAddedAll = 40,

    // Destruction/leaving battlefield
    Destroyed = 41,
    Sacrificed = 42,
    SacrificedOnce = 43,
    Exiled = 44,
    Discarded = 45,
    DiscardedAll = 46,
    Milled = 47,
    MilledOnce = 48,
    MilledAll = 49,

    // State changes
    BecomesTarget = 50,
    BecomesTargetOnce = 51,
    Taps = 52,
    Untaps = 53,
    TapAll = 54,
    UntapAll = 55,
    Transformed = 56,
    FlippedCoin = 57,
    RolledDie = 58,
    RolledDieOnce = 59,
    Clashed = 60,
    PhaseIn = 61,
    PhaseOut = 62,
    PhaseOutAll = 63,
    TurnFaceUp = 64,

    // Tokens
    TokenCreated = 65,
    TokenCreatedOnce = 66,

    // Attach/equip
    Attached = 67,
    Unattached = 68,

    // Controller changes
    ChangesController = 69,

    // Phase triggers
    Phase = 70,
    TurnBegin = 71,

    // Special zones/actions
    LandPlayed = 72,
    Cycled = 73,
    Explores = 74,
    Investigated = 75,
    Scry = 76,
    Surveil = 77,
    Drawn = 78,
    Fight = 79,
    FightOnce = 80,
    Devoured = 81,
    Mutates = 82,
    Evolved = 83,
    Adapt = 84,
    Championed = 85,
    Exploited = 86,

    // Monarch/initiative
    BecomeMonarch = 87,
    TakesInitiative = 88,

    // Modern mechanics
    CollectEvidence = 89,
    CommitCrime = 90,
    Discover = 91,
    Enlisted = 92,
    Exerted = 93,
    Forage = 94,
    Foretell = 95,
    GiveGift = 96,
    ManifestDread = 97,
    Mentored = 98,
    RingTemptsYou = 99,
    Specializes = 100,
    Trains = 101,
    VisitAttraction = 102,
    Vote = 103,

    // Vehicles/contraptions
    BecomesCrewed = 104,
    BecomesSaddled = 105,
    Crewed = 106,
    Saddled = 107,
    Stationed = 108,
    CrankContraption = 109,

    // Class/saga/room
    ClassLevelGained = 110,
    CaseSolved = 111,
    RoomEntered = 112,
    DungeonCompleted = 113,
    UnlockDoor = 114,
    FullyUnlock = 115,

    // Planar/attraction dice
    PlanarDice = 116,
    ChaosEnsues = 117,
    PlaneswalkedFrom = 118,
    PlaneswalkedTo = 119,
    AssembleContraption = 120,
    SetInMotion = 121,

    // Day/night
    DayTimeChanges = 122,

    // Mana
    ManaAdded = 123,
    ManaExpend = 124,
    TapsForMana = 125,

    // Misc
    Abandoned = 126,
    BecomeMonstrous = 127,
    BecomeRenowned = 128,
    ClaimPrize = 129,
    ConjureAll = 130,
    NewGame = 131,
    PayCumulativeUpkeep = 132,
    PayEcho = 133,
    Shuffled = 134,
    SearchedLibrary = 135,
    SeekAll = 136,

    // Immediate/static
    Always = 137,
    Immediate = 138,

    // Elemental bending
    Airbend = 139,
    Earthbend = 140,
    Firebend = 141,
    Waterbend = 142,
    ElementalBend = 143,
    Revealed = 144,

    COUNT = 145
};

constexpr int NUM_TRIGGER_TYPES = static_cast<int>(TriggerType::COUNT);

inline const char* triggerTypeToString(TriggerType t) {
    switch (t) {
        case TriggerType::ChangesZone: return "ChangesZone";
        case TriggerType::ChangesZoneAll: return "ChangesZoneAll";
        case TriggerType::SpellCast: return "SpellCast";
        case TriggerType::SpellAbilityCast: return "SpellAbilityCast";
        case TriggerType::SpellAbilityCopy: return "SpellAbilityCopy";
        case TriggerType::SpellCopy: return "SpellCopy";
        case TriggerType::SpellCastOrCopy: return "SpellCastOrCopy";
        case TriggerType::AbilityCast: return "AbilityCast";
        case TriggerType::AbilityResolves: return "AbilityResolves";
        case TriggerType::AbilityTriggered: return "AbilityTriggered";
        case TriggerType::Countered: return "Countered";
        case TriggerType::Attacks: return "Attacks";
        case TriggerType::AttackersDeclared: return "AttackersDeclared";
        case TriggerType::AttackersDeclaredOneTarget: return "AttackersDeclaredOneTarget";
        case TriggerType::AttackerBlocked: return "AttackerBlocked";
        case TriggerType::AttackerBlockedOnce: return "AttackerBlockedOnce";
        case TriggerType::AttackerBlockedByCreature: return "AttackerBlockedByCreature";
        case TriggerType::AttackerUnblocked: return "AttackerUnblocked";
        case TriggerType::AttackerUnblockedOnce: return "AttackerUnblockedOnce";
        case TriggerType::Blocks: return "Blocks";
        case TriggerType::BlockersDeclared: return "BlockersDeclared";
        case TriggerType::DamageDone: return "DamageDone";
        case TriggerType::DamageDoneOnce: return "DamageDoneOnce";
        case TriggerType::DamageDoneOnceByController: return "DamageDoneOnceByController";
        case TriggerType::DamageAll: return "DamageAll";
        case TriggerType::DamageDealtOnce: return "DamageDealtOnce";
        case TriggerType::DamagePreventedOnce: return "DamagePreventedOnce";
        case TriggerType::ExcessDamage: return "ExcessDamage";
        case TriggerType::ExcessDamageAll: return "ExcessDamageAll";
        case TriggerType::LifeGained: return "LifeGained";
        case TriggerType::LifeLost: return "LifeLost";
        case TriggerType::LifeLostAll: return "LifeLostAll";
        case TriggerType::PayLife: return "PayLife";
        case TriggerType::LosesGame: return "LosesGame";
        case TriggerType::CounterAdded: return "CounterAdded";
        case TriggerType::CounterAddedOnce: return "CounterAddedOnce";
        case TriggerType::CounterRemoved: return "CounterRemoved";
        case TriggerType::CounterRemovedOnce: return "CounterRemovedOnce";
        case TriggerType::CounterAddedAll: return "CounterAddedAll";
        case TriggerType::CounterPlayerAddedAll: return "CounterPlayerAddedAll";
        case TriggerType::CounterTypeAddedAll: return "CounterTypeAddedAll";
        case TriggerType::Destroyed: return "Destroyed";
        case TriggerType::Sacrificed: return "Sacrificed";
        case TriggerType::SacrificedOnce: return "SacrificedOnce";
        case TriggerType::Exiled: return "Exiled";
        case TriggerType::Discarded: return "Discarded";
        case TriggerType::DiscardedAll: return "DiscardedAll";
        case TriggerType::Milled: return "Milled";
        case TriggerType::MilledOnce: return "MilledOnce";
        case TriggerType::MilledAll: return "MilledAll";
        case TriggerType::BecomesTarget: return "BecomesTarget";
        case TriggerType::BecomesTargetOnce: return "BecomesTargetOnce";
        case TriggerType::Taps: return "Taps";
        case TriggerType::Untaps: return "Untaps";
        case TriggerType::TapAll: return "TapAll";
        case TriggerType::UntapAll: return "UntapAll";
        case TriggerType::Transformed: return "Transformed";
        case TriggerType::FlippedCoin: return "FlippedCoin";
        case TriggerType::RolledDie: return "RolledDie";
        case TriggerType::RolledDieOnce: return "RolledDieOnce";
        case TriggerType::Clashed: return "Clashed";
        case TriggerType::PhaseIn: return "PhaseIn";
        case TriggerType::PhaseOut: return "PhaseOut";
        case TriggerType::PhaseOutAll: return "PhaseOutAll";
        case TriggerType::TurnFaceUp: return "TurnFaceUp";
        case TriggerType::TokenCreated: return "TokenCreated";
        case TriggerType::TokenCreatedOnce: return "TokenCreatedOnce";
        case TriggerType::Attached: return "Attached";
        case TriggerType::Unattached: return "Unattached";
        case TriggerType::ChangesController: return "ChangesController";
        case TriggerType::Phase: return "Phase";
        case TriggerType::TurnBegin: return "TurnBegin";
        case TriggerType::LandPlayed: return "LandPlayed";
        case TriggerType::Cycled: return "Cycled";
        case TriggerType::Explores: return "Explores";
        case TriggerType::Investigated: return "Investigated";
        case TriggerType::Scry: return "Scry";
        case TriggerType::Surveil: return "Surveil";
        case TriggerType::Drawn: return "Drawn";
        case TriggerType::Fight: return "Fight";
        case TriggerType::FightOnce: return "FightOnce";
        case TriggerType::Devoured: return "Devoured";
        case TriggerType::Mutates: return "Mutates";
        case TriggerType::Evolved: return "Evolved";
        case TriggerType::Adapt: return "Adapt";
        case TriggerType::Championed: return "Championed";
        case TriggerType::Exploited: return "Exploited";
        case TriggerType::BecomeMonarch: return "BecomeMonarch";
        case TriggerType::TakesInitiative: return "TakesInitiative";
        case TriggerType::CollectEvidence: return "CollectEvidence";
        case TriggerType::CommitCrime: return "CommitCrime";
        case TriggerType::Discover: return "Discover";
        case TriggerType::Enlisted: return "Enlisted";
        case TriggerType::Exerted: return "Exerted";
        case TriggerType::Forage: return "Forage";
        case TriggerType::Foretell: return "Foretell";
        case TriggerType::GiveGift: return "GiveGift";
        case TriggerType::ManifestDread: return "ManifestDread";
        case TriggerType::Mentored: return "Mentored";
        case TriggerType::RingTemptsYou: return "RingTemptsYou";
        case TriggerType::Specializes: return "Specializes";
        case TriggerType::Trains: return "Trains";
        case TriggerType::VisitAttraction: return "VisitAttraction";
        case TriggerType::Vote: return "Vote";
        case TriggerType::BecomesCrewed: return "BecomesCrewed";
        case TriggerType::BecomesSaddled: return "BecomesSaddled";
        case TriggerType::Crewed: return "Crewed";
        case TriggerType::Saddled: return "Saddled";
        case TriggerType::Stationed: return "Stationed";
        case TriggerType::CrankContraption: return "CrankContraption";
        case TriggerType::ClassLevelGained: return "ClassLevelGained";
        case TriggerType::CaseSolved: return "CaseSolved";
        case TriggerType::RoomEntered: return "RoomEntered";
        case TriggerType::DungeonCompleted: return "DungeonCompleted";
        case TriggerType::UnlockDoor: return "UnlockDoor";
        case TriggerType::FullyUnlock: return "FullyUnlock";
        case TriggerType::PlanarDice: return "PlanarDice";
        case TriggerType::ChaosEnsues: return "ChaosEnsues";
        case TriggerType::PlaneswalkedFrom: return "PlaneswalkedFrom";
        case TriggerType::PlaneswalkedTo: return "PlaneswalkedTo";
        case TriggerType::AssembleContraption: return "AssembleContraption";
        case TriggerType::SetInMotion: return "SetInMotion";
        case TriggerType::DayTimeChanges: return "DayTimeChanges";
        case TriggerType::ManaAdded: return "ManaAdded";
        case TriggerType::ManaExpend: return "ManaExpend";
        case TriggerType::TapsForMana: return "TapsForMana";
        case TriggerType::Abandoned: return "Abandoned";
        case TriggerType::BecomeMonstrous: return "BecomeMonstrous";
        case TriggerType::BecomeRenowned: return "BecomeRenowned";
        case TriggerType::ClaimPrize: return "ClaimPrize";
        case TriggerType::ConjureAll: return "ConjureAll";
        case TriggerType::NewGame: return "NewGame";
        case TriggerType::PayCumulativeUpkeep: return "PayCumulativeUpkeep";
        case TriggerType::PayEcho: return "PayEcho";
        case TriggerType::Shuffled: return "Shuffled";
        case TriggerType::SearchedLibrary: return "SearchedLibrary";
        case TriggerType::SeekAll: return "SeekAll";
        case TriggerType::Always: return "Always";
        case TriggerType::Immediate: return "Immediate";
        case TriggerType::Airbend: return "Airbend";
        case TriggerType::Earthbend: return "Earthbend";
        case TriggerType::Firebend: return "Firebend";
        case TriggerType::Waterbend: return "Waterbend";
        case TriggerType::ElementalBend: return "ElementalBend";
        case TriggerType::Revealed: return "Revealed";
        default: return "Unknown";
    }
}

// Parse TriggerType from card script string (case-insensitive)
TriggerType parseTriggerType(const std::string& s);

} // namespace forge
