#pragma once

#include <string>
#include <vector>

namespace forge {

// Counter types used on cards and players
// Maps to forge.game.card.CounterEnumType
// Using integer constants instead of enum to avoid a 170-value enum
// Key counter types:
namespace CounterType {
    // P/T Counters
    constexpr int P1P1 = 0;
    constexpr int M1M1 = 1;
    constexpr int P0P1 = 2;
    constexpr int P1P0 = 3;
    constexpr int M0M1 = 4;
    constexpr int M1M0 = 5;
    constexpr int P0P2 = 6;
    constexpr int P2P0 = 7;
    constexpr int P1P2 = 8;
    constexpr int P2P2 = 9;
    constexpr int M0M2 = 10;
    constexpr int M2M1 = 11;
    constexpr int M2M2 = 12;
    constexpr int M1M0_STUN = 13; // stun counter

    // Loyalty/Defense
    constexpr int LOYALTY = 20;
    constexpr int DEFENSE = 21;

    // Player Counters
    constexpr int ENERGY = 30;
    constexpr int POISON = 31;
    constexpr int EXPERIENCE = 32;
    constexpr int RAD = 33;
    constexpr int TICKET = 34;

    // Special Mechanics
    constexpr int LORE = 40;       // Saga counters
    constexpr int QUEST = 41;
    constexpr int CHARGE = 42;     // e.g., Cultist of the Absolute
    constexpr int SHIELD = 43;
    constexpr int FINALITY = 44;
    constexpr int STUN = 45;
    constexpr int TIME = 46;
    constexpr int LEVEL = 47;
    constexpr int WARD = 48;
    constexpr int TRAINING = 49;
    constexpr int MANA = 50;
    constexpr int TREASURE = 51;
    constexpr int FOOD = 52;
    constexpr int CLUE = 53;
    constexpr int INCUBATION = 54;
    constexpr int PLOT = 55;

    // Keyword Counters (CR 122.1b)
    constexpr int K_FLYING = 60;
    constexpr int K_FIRST_STRIKE = 61;
    constexpr int K_DOUBLE_STRIKE = 62;
    constexpr int K_DEATHTOUCH = 63;
    constexpr int K_HASTE = 64;
    constexpr int K_HEXPROOF = 65;
    constexpr int K_INDESTRUCTIBLE = 66;
    constexpr int K_LIFELINK = 67;
    constexpr int K_MENACE = 68;
    constexpr int K_REACH = 69;
    constexpr int K_SHADOW = 70;
    constexpr int K_TRAMPLE = 71;
    constexpr int K_VIGILANCE = 72;

    // Get display name for a counter type
    std::string getName(int type);
    bool isPTCounter(int type);
    bool isKeywordCounter(int type);
    int getPowerModifier(int type);
    int getToughnessModifier(int type);

    // Parse counter type from script string (case-insensitive)
    // e.g., "P1P1" → 0, "M1M1" → 1, "LOYALTY" → 20, "FEATHER" → 12
    inline int parseCounterType(const std::string& s) {
        // Uppercase for comparison
        std::string upper;
        for (char c : s) {
            if (c >= 'a' && c <= 'z') upper += (char)(c - 32);
            else upper += c;
        }
        if (upper == "P1P1") return P1P1;
        if (upper == "M1M1") return M1M1;
        if (upper == "P0P1") return P0P1;
        if (upper == "P1P0") return P1P0;
        if (upper == "M0M1") return M0M1;
        if (upper == "M1M0") return M1M0;
        if (upper == "P0P2") return P0P2;
        if (upper == "P2P0") return P2P0;
        if (upper == "P1P2") return P1P2;
        if (upper == "P2P2") return P2P2;
        if (upper == "M0M2") return M0M2;
        if (upper == "M2M1") return M2M1;
        if (upper == "M2M2") return M2M2;
        if (upper == "LOYALTY") return LOYALTY;
        if (upper == "DEFENSE") return DEFENSE;
        if (upper == "ENERGY") return ENERGY;
        if (upper == "POISON") return POISON;
        if (upper == "EXPERIENCE") return EXPERIENCE;
        if (upper == "RAD") return RAD;
        if (upper == "TICKET") return TICKET;
        if (upper == "LORE") return LORE;
        if (upper == "QUEST") return QUEST;
        if (upper == "CHARGE") return CHARGE;
        if (upper == "SHIELD") return SHIELD;
        if (upper == "FINALITY") return FINALITY;
        if (upper == "STUN") return STUN;
        if (upper == "TIME") return TIME;
        if (upper == "LEVEL") return LEVEL;
        if (upper == "WARD") return WARD;
        if (upper == "TRAINING") return TRAINING;
        if (upper == "MANA") return MANA;
        if (upper == "TREASURE") return TREASURE;
        if (upper == "FOOD") return FOOD;
        if (upper == "CLUE") return CLUE;
        if (upper == "INCUBATION") return INCUBATION;
        if (upper == "PLOT") return PLOT;
        // Default fallback
        return P1P1;
    }
}

} // namespace forge
