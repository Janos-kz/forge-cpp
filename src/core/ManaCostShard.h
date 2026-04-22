#pragma once

#include <string>
#include <cstdint>

namespace forge {

// ManaAtom extends the basic color bits with additional mana type flags
namespace ManaAtom {
    constexpr uint8_t WHITE      = 1 << 0;
    constexpr uint8_t BLUE       = 1 << 1;
    constexpr uint8_t BLACK      = 1 << 2;
    constexpr uint8_t RED        = 1 << 3;
    constexpr uint8_t GREEN      = 1 << 4;
    constexpr uint8_t COLORLESS  = 1 << 5;
    constexpr uint8_t GENERIC    = 1 << 6; // Numeric mana
    constexpr uint8_t IS_X       = 1 << 7; // X variable

    // Special flags for hybrid/phyrexian detection
    constexpr uint8_t OR_2_GENERIC = 1 << 7;  // e.g., 2/W
    constexpr uint8_t OR_2_LIFE    = 0;        // not stored as separate flag
}

// ManaCostShard: represents a single mana symbol in a cost
// Covers all 50+ possible MTG mana symbols
enum class ManaCostShard : uint8_t {
    // Pure colors
    W = 0,   // {W} - White
    U = 1,   // {U} - Blue
    B = 2,   // {B} - Black
    R = 3,   // {R} - Red
    G = 4,   // {G} - Green
    C = 5,   // {C} - Colorless

    // Hybrid pairs (color/color)
    WU = 6,  // {W/U}
    WB = 7,  // {W/B}
    UB = 8,  // {U/B}
    UR = 9,  // {U/R}
    BR = 10, // {B/R}
    BG = 11, // {B/G}
    RW = 12, // {R/W}
    RG = 13, // {R/G}
    GW = 14, // {G/W}
    GU = 15, // {G/U}

    // "Or 2 generic" pairs (2/color)
    TWO_W = 16, // {2/W}
    TWO_U = 17, // {2/U}
    TWO_B = 18, // {2/B}
    TWO_R = 19, // {2/R}
    TWO_G = 20, // {2/G}

    // "Or colorless" pairs (C/color)
    CW = 21,  // {C/W}
    CU = 22,  // {C/U}
    CB = 23,  // {C/B}
    CR = 24,  // {C/R}
    CG = 25,  // {C/G}

    // Phyrexian mana
    WP = 26,  // {W/P}
    UP = 27,  // {U/P}
    BP = 28,  // {B/P}
    RP = 29,  // {R/P}
    GP = 30,  // {G/P}

    // Snow mana
    S = 31,  // {S} - Snow

    // X mana
    X = 32,  // {X} - Variable

    // Hybrid "1 or" pairs (1/color) - for 3-cost hybrids
    ONE_W = 33, // {1/W} - rare but possible
    ONE_U = 34,
    ONE_B = 35,
    ONE_R = 36,
    ONE_G = 37,

    INVALID = 255
};

// Query methods for ManaCostShard
bool isPureColor(ManaCostShard s);
bool isHybrid(ManaCostShard s);
bool isOr2Generic(ManaCostShard s);
bool isOrColorless(ManaCostShard s);
bool isPhyrexian(ManaCostShard s);
bool isSnow(ManaCostShard s);
bool isX(ManaCostShard s);
int cmcContribution(ManaCostShard s);

// Get the colors associated with a shard
uint8_t getShardColors(ManaCostShard s);
uint8_t getShardColor1(ManaCostShard s);
uint8_t getShardColor2(ManaCostShard s);

// Parse a shard from string like "W", "W/U", "2/W", "W/P", etc.
ManaCostShard parseShard(const std::string& s);

// Get string representation
std::string shardToString(ManaCostShard s);

} // namespace forge
