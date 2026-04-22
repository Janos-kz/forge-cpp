#pragma once

#include "core/MagicColor.h"
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>

namespace forge {

// Core card types (mutually exclusive)
enum class CoreType : uint8_t {
    Artifact,
    Battle,
    Conspiracy,
    Enchantment,
    Creature,
    Dungeon,
    Instant,
    Land,
    Phenomenon,
    Plane,
    Planeswalker,
    Scheme,
    Sorcery,
    Vanguard,
    Kindred,

    FIRST = Artifact,
    LAST = Kindred,
    COUNT = LAST - FIRST + 1
};

// Supertypes (can combine)
enum class Supertype : uint16_t {
    Basic      = 1 << 0,
    Elite      = 1 << 1,
    Host       = 1 << 2,
    Legendary  = 1 << 3,
    Snow       = 1 << 4,
    Ongoing    = 1 << 5,
    World      = 1 << 6,
    ModalDfc   = 1 << 7,  // for MDFC
    Special    = 1 << 8,  // for Specialize cards
    Split      = 1 << 9,  // for split cards
    Token      = 1 << 10,
};

inline Supertype operator|(Supertype a, Supertype b) {
    return static_cast<Supertype>(static_cast<uint16_t>(a) | static_cast<uint16_t>(b));
}
inline Supertype operator&(Supertype a, Supertype b) {
    return static_cast<Supertype>(static_cast<uint16_t>(a) & static_cast<uint16_t>(b));
}
inline bool hasSupertype(Supertype flags, Supertype check) {
    return (static_cast<uint16_t>(flags) & static_cast<uint16_t>(check)) != 0;
}

// CardType: immutable type representation with three layers
class CardType {
public:
    CardType() = default;
    explicit CardType(const std::string& typeLine);

    // Core type queries
    bool hasCoreType(CoreType t) const;
    bool isArtifact()     const { return hasCoreType(CoreType::Artifact); }
    bool isBattle()       const { return hasCoreType(CoreType::Battle); }
    bool isConspiracy()   const { return hasCoreType(CoreType::Conspiracy); }
    bool isEnchantment()  const { return hasCoreType(CoreType::Enchantment); }
    bool isCreature()     const { return hasCoreType(CoreType::Creature); }
    bool isDungeon()      const { return hasCoreType(CoreType::Dungeon); }
    bool isInstant()      const { return hasCoreType(CoreType::Instant); }
    bool isLand()         const { return hasCoreType(CoreType::Land); }
    bool isPhenomenon()   const { return hasCoreType(CoreType::Phenomenon); }
    bool isPlane()        const { return hasCoreType(CoreType::Plane); }
    bool isPlaneswalker() const { return hasCoreType(CoreType::Planeswalker); }
    bool isScheme()       const { return hasCoreType(CoreType::Scheme); }
    bool isSorcery()      const { return hasCoreType(CoreType::Sorcery); }
    bool isVanguard()     const { return hasCoreType(CoreType::Vanguard); }
    bool isKindred()      const { return hasCoreType(CoreType::Kindred); }

    // Supertype queries
    bool hasSupertype(Supertype s) const;
    bool isBasic()      const { return hasSupertype(Supertype::Basic); }
    bool isLegendary()  const { return hasSupertype(Supertype::Legendary); }
    bool isSnow()       const { return hasSupertype(Supertype::Snow); }
    bool isWorld()      const { return hasSupertype(Supertype::World); }
    bool isElite()      const { return hasSupertype(Supertype::Elite); }
    bool isHost()       const { return hasSupertype(Supertype::Host); }
    bool isOngoing()    const { return hasSupertype(Supertype::Ongoing); }

    // Subtype queries
    bool hasSubtype(const std::string& sub) const;
    const std::unordered_set<std::string>& getSubtypes() const { return subtypes_; }
    bool hasCreatureSubtype(const std::string& sub) const;
    bool hasLandSubtype(const std::string& sub) const;
    bool hasEnchantmentSubtype(const std::string& sub) const;
    bool hasPlaneswalkerSubtype(const std::string& sub) const;
    bool hasArtifactSubtype(const std::string& sub) const;
    bool hasBattleSubtype(const std::string& sub) const;

    // Composite queries
    bool isPermanent() const;
    bool isSpell() const;
    bool sharesCreatureTypeWith(const CardType& other) const;
    bool sharesLandTypeWith(const CardType& other) const;
    bool sharesAnySubtypeWith(const CardType& other) const;

    // Historic (Artifact, Legendary, Saga)
    bool isHistoric() const;

    // Party (Cleric, Rogue, Warrior, Wizard)
    bool isParty() const;

    // Outlaw (Assassin, Mercenary, Pirate, Rogue, Warlock)
    bool isOutlaw() const;

    // Full type line
    std::string toString() const;

    // Add type (used during parsing)
    void addCoreType(CoreType t);
    void addSupertype(Supertype s);
    void addSubtype(const std::string& sub);

    // Get the first core type
    CoreType getFirstCoreType() const;

    // Check if type is empty
    bool isEmpty() const;

private:
    uint16_t supertypes_ = 0; // bitmask, see Supertype enum
    std::vector<CoreType> coreTypes_;
    std::unordered_set<std::string> subtypes_;
};

// Parse a core type from string
CoreType parseCoreType(const std::string& s);
Supertype parseSupertype(const std::string& s);

// Known subtype sets for validation
namespace KnownSubtypes {
    bool isCreatureType(const std::string& s);
    bool isLandType(const std::string& s);
    bool isEnchantmentType(const std::string& s);
    bool isArtifactType(const std::string& s);
    bool isPlaneswalkerType(const std::string& s);
    bool isBattleType(const std::string& s);
    bool isSpellType(const std::string& s);
    bool isDungeonType(const std::string& s);
    bool isPlanarType(const std::string& s);
    bool isSchemeType(const std::string& s);
}

} // namespace forge
