#include "core/CardType.h"
#include <algorithm>
#include <sstream>

namespace forge {

// ============================================================================
// Known subtypes for validation
// ============================================================================
namespace KnownSubtypes {
    // Common creature types (not exhaustive, but covers most)
    static const std::unordered_set<std::string> CREATURE_TYPES = {
        "Advisor","Ally","Angel","Antelope","Ape","Archer","Archon","Artificer",
        "Assassin","Assembly-Worker","Astartes","Astronaut","Atog","Aura Thief",
        "Aviator","Azra","Badger","Basilisk","Bat","Bear","Beaver","Beeble",
        "Berserker","Bird","Blight","Blob","Boar","Bringer","Brushwagg",
        "Camarid","Cameleon","Camel","Caribou","Carrier","Cat","Centaur",
        "Cephalid","Chimera","Citizen","Cleric","Cockatrice","Construct",
        "Contract Killer","Coward","Crab","Crocodile","Cursed","Cyclops",
        "Dauthi","Demon","Deserter","Devil","Dinosaur","Djinn","Doctor",
        "Dog","Dragon","Drake","Dreadnought","Drone","Druid","Dryad","Dwarf",
        "Egg","Elder","Elemental","Elephant","Elf","Elk","Employee",
        "Eye","Faerie","Familiar","Ferret","Fish","Flagbearer","Fox","Frog",
        "Fungus","Gargoyle","Germ","Giant","Gith","Gnoll","Gnome","Goat",
        "Goblin","God","Golem","Gorgon","Graveborn","Gremlin","Griffin",
        "Guest","Hag","Halfling","Harbinger","Homarid","Horror","Human",
        "Hydra","Illusion","Imp","Incarnation","Inkborn","Insect","Jackal",
        "Jellyfish","Juggernaut","Kavu","Keyrune","Kithkin","Knight","Kobold",
        "Kraken","Lamia","Lammasu","Leech","Lepreconst","Leviathan","Lhurgoyf",
        "Licorn","Lizard","Mammoth","Masticore","Mercenary","Merfolk",
        "Metathran","Minion","Mite","Mole","Monger","Mongoose","Monk",
        "Monster","Moonfolk","Mouse","Mutant","Myr","Mystic","Naga",
        "Nautilus","Nephilim","Nightmare","Ninja","Noble","Noggle","Nomad",
        "Nymph","Octopus","Ogre","Ooze","Orb","Oracle","Orc","Orgg",
        "Ouphe","Ox","Oyster","Pangolin","Peasant","Pegasus","Pentavite",
        "Pest","Phelddagrif","Phyrexian","Pirate","Plant","Powerstone",
        "Praetor","Primordial","Prism","Processor","Prophet","Rabbit",
        "Raccoon","Ranger","Rat","Rebel","Reflection","Rhino","Rigger",
        "Robot","Rogue","Sable","Salamander","Samurai","Sand","Saproling",
        "Satyr","Scarecrow","Scientist","Scion","Scout","Sculpture","Serf",
        "Serpent","Servo","Shade","Shaman","Shapeshifter","Sheep","Siren",
        "Skeleton","Slith","Sliver","Slug","Snake","Soldier","Soltari",
        "Spawn","Specter","Spellshaper","Sphinx","Spider","Spike","Spirit",
        "Splinter","Sponge","Squid","Squirrel","Starfish","Surrakar","Survivor",
        "Tetravite","Thalakos","Thopter","Thrull","Tiefling","Treefolk",
        "Troll","Turtle","Unicorn","Vampire","Vedalken","Viashino","Volver",
        "Wall","Warlock","Warrior","Weird","Werewolf","Whale","Wizard","Wolf",
        "Wolverine","Wombat","Wraith","Wurm","Yeti","Zombie",
        // Special types
        "Assassin","Mercenary","Pirate","Rogue","Warlock", // Outlaw
        "Cleric","Rogue","Warrior","Wizard", // Party
    };

    static const std::unordered_set<std::string> LAND_TYPES = {
        "Desert","Forest","Gate","Island","Lair","Mountain","Plains",
        "Swamp","Urza's","Mine","Power-Plant","Tower","Academy",
        "Grove","Sanctum","Pool","Cave","Cloud","Field","Heath",
        "Glimmervoid","Mesa","Tundra","Volcanic","Island","Savanna",
        "Tropical","Wastes","Treasure","Vault","Haven","Mines",
        // More basic land types and non-basic types
    };

    static const std::unordered_set<std::string> ENCHANTMENT_TYPES = {
        "Aura","Cartouche","Curse","Rune","Saga","Shrine","Saga",
        "Background","Class","Role","Case","Meditation","Eidolon","Lesson",
        "Constellation","Blood","Domain","Siege",
    };

    static const std::unordered_set<std::string> ARTIFACT_TYPES = {
        "Clue","Equipment","Fortification","Food","Gold","Treasure",
        "Vehicle","Contraption","Relic","Saga","Attraction",
        "Blood","Chest","Gem","Room","Schematic","Trap",
    };

    static const std::unordered_set<std::string> PLANESWALKER_TYPES = {
        "Ajani","Aminatou","Angrath","Arlinn","Ashiok","Azorius",
        "Bolas","Calix","Carnage","Chandra","Dack","Daretti","Davriel",
        "Domri","Dovin","Elspeth","Emmara","Estrid","Freyalise","Garruk",
        "Gideon","Huatli","Jace","Jaya","Jeska","Kaito","Karn","Kaya",
        "Kiora","Koth","Liliana","Lukka","Luxria","Malcolm","Marchesa",
        "Mental","Minsc","Nahiri","Narset","Nicol","Nissa","Nixilis",
        "Ob","Oko","Oloro","Omnath","Ral","Ral","Rayne","Rowan","Ruric",
        "Saheeli","Samut","Sarkhan","Serra","Sorin","Svr","Tamiyo",
        "Teferi","Tezzeret","Thalia","Tibalt","Tirel","Tolsimir","Ugin",
        "Ulamog","Urza","Valki","Venser","Vivien","Vraska","Wanderer",
        "Warren","Wen","Will","Wrenn","Xenagos","Yasova","Zariel","Zedruu",
        "Niko","Koth","Vronos","Elspeth","Krenko",
    };

    static const std::unordered_set<std::string> BATTLE_TYPES = {
        "Siege",
    };

    static const std::unordered_set<std::string> SPELL_TYPES = {
        "Arcane","Trap","Lesson",
    };

    static const std::unordered_set<std::string> DUNGEON_TYPES = {
        "Room",
    };

    static const std::unordered_set<std::string> PLANAR_TYPES = {
        "Kamigawa","Innistrad","Zendikar","Ravnica","Alara","Lorwyn",
        "Mirrodin","Tarkir","Theros","Ixalan","Eldraine","New",
    };

    static const std::unordered_set<std::string> SCHEME_TYPES = {
        "Ongoing","Evil","Plot",
    };

    bool isCreatureType(const std::string& s) {
        return CREATURE_TYPES.count(s) > 0;
    }
    bool isLandType(const std::string& s) {
        return LAND_TYPES.count(s) > 0;
    }
    bool isEnchantmentType(const std::string& s) {
        return ENCHANTMENT_TYPES.count(s) > 0;
    }
    bool isArtifactType(const std::string& s) {
        return ARTIFACT_TYPES.count(s) > 0;
    }
    bool isPlaneswalkerType(const std::string& s) {
        return PLANESWALKER_TYPES.count(s) > 0;
    }
    bool isBattleType(const std::string& s) {
        return BATTLE_TYPES.count(s) > 0;
    }
    bool isSpellType(const std::string& s) {
        return SPELL_TYPES.count(s) > 0;
    }
    bool isDungeonType(const std::string& s) {
        return DUNGEON_TYPES.count(s) > 0;
    }
    bool isPlanarType(const std::string& s) {
        return PLANAR_TYPES.count(s) > 0;
    }
    bool isSchemeType(const std::string& s) {
        return SCHEME_TYPES.count(s) > 0;
    }
}

// ============================================================================
// Core type / supertype parsing
// ============================================================================

CoreType parseCoreType(const std::string& s) {
    std::string lower = s;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    if (lower == "artifact")     return CoreType::Artifact;
    if (lower == "battle")       return CoreType::Battle;
    if (lower == "conspiracy")   return CoreType::Conspiracy;
    if (lower == "enchantment")  return CoreType::Enchantment;
    if (lower == "creature")     return CoreType::Creature;
    if (lower == "dungeon")      return CoreType::Dungeon;
    if (lower == "instant")      return CoreType::Instant;
    if (lower == "land")         return CoreType::Land;
    if (lower == "phenomenon")   return CoreType::Phenomenon;
    if (lower == "plane")        return CoreType::Plane;
    if (lower == "planeswalker") return CoreType::Planeswalker;
    if (lower == "scheme")       return CoreType::Scheme;
    if (lower == "sorcery")      return CoreType::Sorcery;
    if (lower == "vanguard")     return CoreType::Vanguard;
    if (lower == "kindred")      return CoreType::Kindred;

    return CoreType::LAST; // invalid
}

Supertype parseSupertype(const std::string& s) {
    std::string lower = s;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    if (lower == "basic")     return Supertype::Basic;
    if (lower == "elite")     return Supertype::Elite;
    if (lower == "host")      return Supertype::Host;
    if (lower == "legendary") return Supertype::Legendary;
    if (lower == "snow")      return Supertype::Snow;
    if (lower == "ongoing")   return Supertype::Ongoing;
    if (lower == "world")     return Supertype::World;
    if (lower == "special")   return Supertype::Special;
    if (lower == "token")     return Supertype::Token;

    return static_cast<Supertype>(0);
}

// ============================================================================
// CardType implementation
// ============================================================================

CardType::CardType(const std::string& typeLine) {
    // Parse type line: "Legendary Creature — Elf Druid"
    // or: "Basic Land — Island"
    // or: "Instant" (no dash)
    std::istringstream stream(typeLine);
    std::string token;
    bool pastDash = false;

    while (stream >> token) {
        if (token == "—" || token == "-" || token == "—") {
            pastDash = true;
            continue;
        }

        if (!pastDash) {
            // Could be supertype or core type
            Supertype sup = parseSupertype(token);
            if (sup != static_cast<Supertype>(0)) {
                addSupertype(sup);
            } else {
                CoreType core = parseCoreType(token);
                if (core != CoreType::LAST) {
                    addCoreType(core);
                }
            }
        } else {
            // Subtypes
            addSubtype(token);
        }
    }
}

bool CardType::hasCoreType(CoreType t) const {
    for (auto ct : coreTypes_) {
        if (ct == t) return true;
    }
    return false;
}

bool CardType::hasSupertype(Supertype s) const {
    return (static_cast<uint16_t>(supertypes_) & static_cast<uint16_t>(s)) != 0;
}

bool CardType::hasSubtype(const std::string& sub) const {
    return subtypes_.count(sub) > 0;
}

bool CardType::hasCreatureSubtype(const std::string& sub) const {
    return isCreature() && hasSubtype(sub);
}

bool CardType::hasLandSubtype(const std::string& sub) const {
    return isLand() && hasSubtype(sub);
}

bool CardType::hasEnchantmentSubtype(const std::string& sub) const {
    return isEnchantment() && hasSubtype(sub);
}

bool CardType::hasPlaneswalkerSubtype(const std::string& sub) const {
    return isPlaneswalker() && hasSubtype(sub);
}

bool CardType::hasArtifactSubtype(const std::string& sub) const {
    return isArtifact() && hasSubtype(sub);
}

bool CardType::hasBattleSubtype(const std::string& sub) const {
    return isBattle() && hasSubtype(sub);
}

bool CardType::isPermanent() const {
    return isArtifact() || isBattle() || isCreature() || isDungeon() ||
           isEnchantment() || isLand() || isPlaneswalker() || isKindred();
}

bool CardType::isSpell() const {
    return isInstant() || isSorcery();
}

bool CardType::sharesCreatureTypeWith(const CardType& other) const {
    if (!isCreature() || !other.isCreature()) return false;
    for (const auto& sub : subtypes_) {
        if (other.hasSubtype(sub)) return true;
    }
    return false;
}

bool CardType::sharesLandTypeWith(const CardType& other) const {
    if (!isLand() || !other.isLand()) return false;
    for (const auto& sub : subtypes_) {
        if (other.hasSubtype(sub)) return true;
    }
    return false;
}

bool CardType::sharesAnySubtypeWith(const CardType& other) const {
    for (const auto& sub : subtypes_) {
        if (other.hasSubtype(sub)) return true;
    }
    return false;
}

bool CardType::isHistoric() const {
    return isArtifact() || isLegendary() || hasSubtype("Saga");
}

bool CardType::isParty() const {
    return hasSubtype("Cleric") || hasSubtype("Rogue") ||
           hasSubtype("Warrior") || hasSubtype("Wizard");
}

bool CardType::isOutlaw() const {
    return hasSubtype("Assassin") || hasSubtype("Mercenary") ||
           hasSubtype("Pirate") || hasSubtype("Rogue") ||
           hasSubtype("Warlock");
}

std::string CardType::toString() const {
    std::string result;

    // Supertypes
    if (isBasic()) result += "Basic ";
    if (isLegendary()) result += "Legendary ";
    if (isSnow()) result += "Snow ";
    if (isWorld()) result += "World ";
    if (isElite()) result += "Elite ";
    if (isOngoing()) result += "Ongoing ";

    // Core types
    static const char* CORE_NAMES[] = {
        "Artifact", "Battle", "Conspiracy", "Enchantment", "Creature",
        "Dungeon", "Instant", "Land", "Phenomenon", "Plane",
        "Planeswalker", "Scheme", "Sorcery", "Vanguard", "Kindred"
    };
    bool first = true;
    for (auto ct : coreTypes_) {
        if (!first) result += " ";
        result += CORE_NAMES[static_cast<int>(ct)];
        first = false;
    }

    // Subtypes
    if (!subtypes_.empty()) {
        result += " — ";
        first = true;
        for (const auto& sub : subtypes_) {
            if (!first) result += " ";
            result += sub;
            first = false;
        }
    }

    return result;
}

void CardType::addCoreType(CoreType t) {
    for (auto ct : coreTypes_) {
        if (ct == t) return;
    }
    coreTypes_.push_back(t);
}

void CardType::addSupertype(Supertype s) {
    supertypes_ |= static_cast<uint16_t>(s);
}

void CardType::addSubtype(const std::string& sub) {
    subtypes_.insert(sub);
}

CoreType CardType::getFirstCoreType() const {
    return coreTypes_.empty() ? CoreType::LAST : coreTypes_[0];
}

bool CardType::isEmpty() const {
    return coreTypes_.empty() && supertypes_ == 0 && subtypes_.empty();
}

} // namespace forge
