#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace forge {

// Card rarity
enum class CardRarity : char {
    BasicLand  = 'L',  // Basic land
    Common     = 'C',
    Uncommon   = 'U',
    Rare       = 'R',
    MythicRare = 'M',
    Special    = 'S',
    Token      = 'T',
    Unknown    = '?'
};

// Parse rarity from char/string
inline CardRarity parseRarity(char c) {
    switch (c) {
        case 'L': return CardRarity::BasicLand;
        case 'C': return CardRarity::Common;
        case 'U': return CardRarity::Uncommon;
        case 'R': return CardRarity::Rare;
        case 'M': return CardRarity::MythicRare;
        case 'S': return CardRarity::Special;
        case 'T': return CardRarity::Token;
        default:  return CardRarity::Unknown;
    }
}

inline std::string rarityToString(CardRarity r) {
    switch (r) {
        case CardRarity::BasicLand:  return "Basic Land";
        case CardRarity::Common:     return "Common";
        case CardRarity::Uncommon:   return "Uncommon";
        case CardRarity::Rare:       return "Rare";
        case CardRarity::MythicRare: return "Mythic Rare";
        case CardRarity::Special:    return "Special";
        case CardRarity::Token:      return "Token";
        default:                     return "Unknown";
    }
}

// How multi-faced cards split their faces
enum class CardSplitType {
    None,        // Single-faced card
    Transform,   // DFC (e.g., Huntmaster of the Fells)
    Meld,        // Meld pair (e.g., Urza's Saga -> Urza's Workshop)
    Split,       // Split card (e.g., Fire // Ice)
    Flip,        // Flip card (e.g., Budoka Gardener)
    Adventure,   // Adventure card (e.g., Bonecrusher Giant)
    Omen,        // Omen card (e.g., Valgavoth's Lair)
    Modal,       // Modal DFC (MDFC)
    Prepare,     // Prepare card (e.g., Village Watch // Village Ransacker)
    Specialize,  // Specialize card (e.g., Starlight Spectacular)
    Reversible,  // Reversible card (e.g., Tovolar's Huntmaster)
};

// Card face/state names
enum class CardStateName : uint8_t {
    Original = 0,
    FaceDown = 1,
    Flipped  = 2,
    Backside = 3,
    Meld     = 4,
    LeftSplit  = 5,
    RightSplit = 6,
    Secondary  = 7,
    PreparedSpell = 8,
    EmptyRoom     = 9,
    SpecializeW   = 10,
    SpecializeU   = 11,
    SpecializeB   = 12,
    SpecializeR   = 13,
    SpecializeG   = 14,
    Count         = 15
};

// Parse CardSplitType from string
CardSplitType parseSplitType(const std::string& s);
std::string splitTypeToString(CardSplitType t);

// Game piece type (for distinguishing cards, tokens, etc.)
enum class GamePieceType : uint8_t {
    Card = 0,
    Token = 1,
    Emblem = 2,
    Counter = 3,
    Dungeon = 4,
    Plane = 5,
    Scheme = 6,
    Phenomenon = 7,
    Effect = 8,
    CopiedSpell = 9,
    Attraction = 10,
    Contraption = 11
};

std::string cardStateNameToString(CardStateName s);

} // namespace forge
