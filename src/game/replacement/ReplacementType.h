#pragma once

#include <string>

namespace forge {

// ReplacementType: the event type a replacement effect responds to
// Maps to forge.game.replacement.ReplacementType
enum class ReplacementType : uint16_t {
    // Zone changes
    Move = 0,               // Card moves between zones
    Moved = 1,              // Card has moved
    MoveToGraveyard = 2,    // Card would be put into graveyard
    Discard = 3,            // Card would be discarded
    Draw = 4,               // Card would be drawn
    Destroy = 5,            // Permanent would be destroyed
    Exile = 6,              // Permanent would be exiled
    Tap = 7,                // Permanent would be tapped
    Untap = 8,              // Permanent would become untapped
    GainControl = 9,        // Permanent would change controller
    Transform = 10,         // Permanent would transform
    Counter = 11,           // Spell would be countered
    CounterAdded = 12,      // Counter would be placed
    CounterRemoved = 13,    // Counter would be removed

    // Damage
    DamageDone = 14,        // Damage would be dealt
    DamageReceived = 15,    // Damage would be received
    DamageDealtBy = 16,     // Damage would be dealt by source

    // Life
    LifeGained = 17,        // Life would be gained
    LifeLost = 18,          // Life would be lost

    // Tokens
    TokenCreated = 19,      // Token would be created

    // Special
    TurnBegin = 20,         // Turn would begin
    Phase = 21,             // Phase would start
    DeclareAttackers = 22,  // Attackers would be declared
    DeclareBlockers = 23,   // Blockers would be declared
    SetInMotion = 24,       // Planes would be set in motion
    Planeswalk = 25,        // Planeswalk would occur
    RollPlanarDice = 26,    // Planar die would be rolled

    // Counters (additional)
    CountersPut = 27,       // Counters would be put
    CountersRemoved = 28,   // Counters would be removed

    // Additional zone
    PlayLand = 29,          // Land would be played
    EntersBattlefield = 30, // Permanent would enter battlefield
    LeavesBattlefield = 31, // Permanent would leave battlefield
    Dies = 32,              // Creature would die

    COUNT = 33
};

constexpr int NUM_REPLACEMENT_TYPES = static_cast<int>(ReplacementType::COUNT);

inline ReplacementType parseReplacementType(const std::string& s) {
    std::string lower = s;
    for (auto& c : lower) c = tolower(c);
    if (lower == "move") return ReplacementType::Move;
    if (lower == "moved") return ReplacementType::Moved;
    if (lower == "movetograveyard" || lower == "dies") return ReplacementType::MoveToGraveyard;
    if (lower == "discard") return ReplacementType::Discard;
    if (lower == "draw") return ReplacementType::Draw;
    if (lower == "destroy") return ReplacementType::Destroy;
    if (lower == "exile") return ReplacementType::Exile;
    if (lower == "tap") return ReplacementType::Tap;
    if (lower == "untap") return ReplacementType::Untap;
    if (lower == "gaincontrol") return ReplacementType::GainControl;
    if (lower == "transform") return ReplacementType::Transform;
    if (lower == "counter" || lower == "countered") return ReplacementType::Counter;
    if (lower == "counteradded") return ReplacementType::CounterAdded;
    if (lower == "counterremoved") return ReplacementType::CounterRemoved;
    if (lower == "damagedone") return ReplacementType::DamageDone;
    if (lower == "damagereceived") return ReplacementType::DamageReceived;
    if (lower == "damagedealtby") return ReplacementType::DamageDealtBy;
    if (lower == "lifegained") return ReplacementType::LifeGained;
    if (lower == "lifelost") return ReplacementType::LifeLost;
    if (lower == "entersbattlefield") return ReplacementType::EntersBattlefield;
    return ReplacementType::COUNT; // invalid
}

inline const char* replacementTypeToString(ReplacementType t) {
    switch (t) {
        case ReplacementType::Move: return "Move";
        case ReplacementType::Moved: return "Moved";
        case ReplacementType::MoveToGraveyard: return "MoveToGraveyard";
        case ReplacementType::Discard: return "Discard";
        case ReplacementType::Draw: return "Draw";
        case ReplacementType::Destroy: return "Destroy";
        case ReplacementType::Exile: return "Exile";
        case ReplacementType::Tap: return "Tap";
        case ReplacementType::Untap: return "Untap";
        case ReplacementType::GainControl: return "GainControl";
        case ReplacementType::Transform: return "Transform";
        case ReplacementType::Counter: return "Counter";
        case ReplacementType::CounterAdded: return "CounterAdded";
        case ReplacementType::CounterRemoved: return "CounterRemoved";
        case ReplacementType::DamageDone: return "DamageDone";
        case ReplacementType::DamageReceived: return "DamageReceived";
        case ReplacementType::DamageDealtBy: return "DamageDealtBy";
        case ReplacementType::LifeGained: return "LifeGained";
        case ReplacementType::LifeLost: return "LifeLost";
        case ReplacementType::TokenCreated: return "TokenCreated";
        case ReplacementType::TurnBegin: return "TurnBegin";
        case ReplacementType::Phase: return "Phase";
        case ReplacementType::DeclareAttackers: return "DeclareAttackers";
        case ReplacementType::DeclareBlockers: return "DeclareBlockers";
        case ReplacementType::SetInMotion: return "SetInMotion";
        case ReplacementType::Planeswalk: return "Planeswalk";
        case ReplacementType::RollPlanarDice: return "RollPlanarDice";
        case ReplacementType::CountersPut: return "CountersPut";
        case ReplacementType::CountersRemoved: return "CountersRemoved";
        case ReplacementType::PlayLand: return "PlayLand";
        case ReplacementType::EntersBattlefield: return "EntersBattlefield";
        case ReplacementType::LeavesBattlefield: return "LeavesBattlefield";
        case ReplacementType::Dies: return "Dies";
        default: return "Unknown";
    }
}

} // namespace forge
