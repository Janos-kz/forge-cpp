#pragma once

#include <string>
#include <array>
#include <cstdint>

namespace forge {

// Phase types in Magic turn order
// Maps to forge.game.phase.PhaseType
enum class PhaseType : uint8_t {
    Untap = 0,
    Upkeep,
    Draw,
    Main1,
    CombatBegin,
    CombatDeclareAttackers,
    CombatDeclareBlockers,
    CombatFirstStrikeDamage,
    CombatDamage,
    CombatEnd,
    Main2,
    EndOfTurn,
    Cleanup,
    COUNT
};

constexpr int NUM_PHASES = static_cast<int>(PhaseType::COUNT);

// Parse PhaseType from card script string (case-insensitive)
inline PhaseType parsePhaseType(const std::string& s) {
    std::string lower = s;
    for (auto& c : lower) c = tolower(c);
    if (lower == "untap") return PhaseType::Untap;
    if (lower == "upkeep") return PhaseType::Upkeep;
    if (lower == "draw") return PhaseType::Draw;
    if (lower == "main1" || lower == "precombatmain") return PhaseType::Main1;
    if (lower == "main2" || lower == "postcombatmain") return PhaseType::Main2;
    if (lower == "combatbegin" || lower == "begincombat") return PhaseType::CombatBegin;
    if (lower == "endofturn") return PhaseType::EndOfTurn;
    if (lower == "cleanup") return PhaseType::Cleanup;
    return PhaseType::COUNT; // invalid
}

inline const char* phaseToString(PhaseType p) {
    switch (p) {
        case PhaseType::Untap:                  return "Untap";
        case PhaseType::Upkeep:                 return "Upkeep";
        case PhaseType::Draw:                   return "Draw";
        case PhaseType::Main1:                  return "Main1";
        case PhaseType::CombatBegin:            return "BeginCombat";
        case PhaseType::CombatDeclareAttackers: return "DeclareAttackers";
        case PhaseType::CombatDeclareBlockers:  return "DeclareBlockers";
        case PhaseType::CombatFirstStrikeDamage:return "FirstStrikeDamage";
        case PhaseType::CombatDamage:           return "CombatDamage";
        case PhaseType::CombatEnd:              return "EndCombat";
        case PhaseType::Main2:                  return "Main2";
        case PhaseType::EndOfTurn:              return "EndOfTurn";
        case PhaseType::Cleanup:                return "Cleanup";
        default:                                return "Unknown";
    }
}

inline bool isMainPhase(PhaseType p) {
    return p == PhaseType::Main1 || p == PhaseType::Main2;
}

inline bool isCombatPhase(PhaseType p) {
    return p >= PhaseType::CombatBegin && p <= PhaseType::CombatEnd;
}

inline bool isDamagePhase(PhaseType p) {
    return p == PhaseType::CombatFirstStrikeDamage || p == PhaseType::CombatDamage;
}

// Get the next phase in turn order
inline PhaseType getNextPhase(PhaseType current) {
    int next = static_cast<int>(current) + 1;
    if (next >= NUM_PHASES) {
        return PhaseType::Untap; // wrap around
    }
    return static_cast<PhaseType>(next);
}

// Phase groups for navigation
constexpr std::array<std::array<PhaseType, 3>, 1> PHASE_GROUP_PRECOMBAT = {{
    { PhaseType::Untap, PhaseType::Upkeep, PhaseType::Draw }
}};

} // namespace forge

