#pragma once

#include <string>
#include <array>
#include <cstdint>

namespace forge {

// Zone types matching forge.game.zone.ZoneType
enum class ZoneType : uint8_t {
    Hand = 0,
    Library,
    Graveyard,
    Battlefield,
    Exile,
    Flashback,
    Command,
    Stack,
    Sideboard,
    Ante,
    Merged,
    SchemeDeck,
    PlanarDeck,
    AttractionDeck,
    Junkyard,
    ContraptionDeck,
    Subgame,
    ExtraHand,
    None,
    COUNT
};

constexpr int NUM_ZONE_TYPES = static_cast<int>(ZoneType::COUNT);

// Parse ZoneType from card script string (case-insensitive)
inline ZoneType parseZoneType(const std::string& s) {
    std::string lower = s;
    for (auto& c : lower) c = tolower(c);
    if (lower == "hand") return ZoneType::Hand;
    if (lower == "library") return ZoneType::Library;
    if (lower == "graveyard" || lower == "grave") return ZoneType::Graveyard;
    if (lower == "battlefield" || lower == "battle" || lower == "inplay") return ZoneType::Battlefield;
    if (lower == "exile" || lower == "exiled") return ZoneType::Exile;
    if (lower == "stack") return ZoneType::Stack;
    if (lower == "command") return ZoneType::Command;
    if (lower == "sideboard") return ZoneType::Sideboard;
    if (lower == "ante") return ZoneType::Ante;
    if (lower == "planardeck" || lower == "planar") return ZoneType::PlanarDeck;
    if (lower == "schemedeck" || lower == "scheme") return ZoneType::SchemeDeck;
    if (lower == "attractiondeck" || lower == "attraction") return ZoneType::AttractionDeck;
    if (lower == "contraptiondeck" || lower == "contraption") return ZoneType::ContraptionDeck;
    if (lower == "junkyard") return ZoneType::Junkyard;
    if (lower == "subgame") return ZoneType::Subgame;
    if (lower == "none" || lower == "any") return ZoneType::None;
    return ZoneType::COUNT; // invalid
}

// Properties for each zone type
struct ZoneTypeProps {
    bool holdsHiddenInfo;
    const char* label;
};

constexpr std::array<ZoneTypeProps, NUM_ZONE_TYPES> ZONE_TYPE_PROPS = {{
    { true,  "Hand" },            // Hand
    { true,  "Library" },         // Library
    { false, "Graveyard" },       // Graveyard
    { false, "Battlefield" },     // Battlefield
    { false, "Exile" },           // Exile
    { false, "Flashback" },       // Flashback
    { false, "Command" },         // Command
    { false, "Stack" },           // Stack
    { true,  "Sideboard" },       // Sideboard
    { false, "Ante" },            // Ante
    { false, "Merged" },          // Merged
    { true,  "SchemeDeck" },      // SchemeDeck
    { true,  "PlanarDeck" },      // PlanarDeck
    { true,  "AttractionDeck" },  // AttractionDeck
    { false, "Junkyard" },        // Junkyard
    { true,  "ContraptionDeck" }, // ContraptionDeck
    { true,  "Subgame" },         // Subgame
    { true,  "ExtraHand" },       // ExtraHand
    { true,  "None" },            // None
}};

inline bool zoneHoldsHiddenInfo(ZoneType zt) {
    return ZONE_TYPE_PROPS[static_cast<int>(zt)].holdsHiddenInfo;
}

inline const char* zoneToString(ZoneType zt) {
    return ZONE_TYPE_PROPS[static_cast<int>(zt)].label;
}

inline bool isDeckZone(ZoneType zt) {
    return zt == ZoneType::Library || zt == ZoneType::SchemeDeck ||
           zt == ZoneType::PlanarDeck || zt == ZoneType::AttractionDeck ||
           zt == ZoneType::ContraptionDeck;
}

inline bool isPartOfCommandZone(ZoneType zt) {
    return zt == ZoneType::Command || zt == ZoneType::SchemeDeck ||
           zt == ZoneType::PlanarDeck || zt == ZoneType::AttractionDeck ||
           zt == ZoneType::ContraptionDeck || zt == ZoneType::Junkyard;
}

inline bool isOrderedZone(ZoneType zt) {
    return zt == ZoneType::Library || zt == ZoneType::SchemeDeck ||
           zt == ZoneType::PlanarDeck || zt == ZoneType::AttractionDeck ||
           zt == ZoneType::ContraptionDeck || zt == ZoneType::Hand ||
           zt == ZoneType::Graveyard || zt == ZoneType::Stack;
}

} // namespace forge
