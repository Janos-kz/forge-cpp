#pragma once

#include "game/ability/ApiType.h"
#include "game/ability/AbilityKey.h"
#include "game/spellability/SpellAbility.h"
#include "game/ZoneType.h"

#include <string>
#include <map>
#include <vector>
#include <set>
#include <memory>

namespace forge {

// Forward declarations
class Card;
class CardState;
class Game;
class Player;

// StaticAbilityType: the kind of static ability
// Maps to forge.game.staticability.StaticAbilityType
enum class StaticAbilityType : uint16_t {
    // Characteristic-defining
    SetColor = 0,
    SetType = 1,
    SetBasePowerToughness = 2,

    // P/T modification
    ModifyPowerToughness = 3,

    // Keywords
    AddKeyword = 4,
    AddAllCreatureKeywords = 5,

    // Abilities
    AddAbility = 6,
    AddTrigger = 7,

    // Control
    GainControl = 8,
    MustAttack = 9,
    MustBlock = 10,
    CantBlock = 11,
    CantBlockBy = 12,
    CantBeTarget = 13,
    CantBeTargetBy = 14,
    CantBeDestroyed = 15,
    CantBeEnchanted = 16,
    CantBeEquipped = 17,
    CantBeDamaged = 18,
    CantBeRegenerated = 19,
    CantHaveCounters = 20,
    CantBeSacrificed = 21,
    CantBeTapped = 22,

    // Mana
    ManaReplacement = 23,
    AddsManaColors = 24,

    // Zone restrictions
    CantCastSpells = 25,
    CantCastFromZone = 26,
    CastWithFlash = 27,

    // Cost modification
    ReduceCost = 28,
    SetCost = 29,

    // Protection
    CantBeBlockedBy = 30,

    // Life
    CantLoseLife = 31,
    CantGainLife = 32,
    CantChangeLifeTotal = 33,

    // Misc
    CantBeCopied = 34,
    CantBeCountered = 35,
    CantTransform = 36,
    CantPhase = 37,
    CantBeExiled = 38,
    CantBeDiscarded = 39,
    MustTarget = 40,

    COUNT = 41
};

// Duration of a continuous effect
enum class EffectDuration {
    Permanent,            // lasts while the card providing it stays in play
    UntilEndOfTurn,       // expires at end of current turn
    ThisPhase,            // expires at end of current phase/step
    UntilYourNextTurn,    // expires at start of controller's next turn
    UntilEndOfCombat,     // expires at end of combat
    WhileOnBattlefield    // lasts while in play (for effect cards in command zone)
};

constexpr int NUM_STATIC_ABILITY_TYPES = static_cast<int>(StaticAbilityType::COUNT);

inline StaticAbilityType parseStaticAbilityType(const std::string& s) {
    std::string lower = s;
    for (auto& c : lower) c = tolower(c);
    if (lower == "setcolor") return StaticAbilityType::SetColor;
    if (lower == "settype") return StaticAbilityType::SetType;
    if (lower == "setbasepowertoughness") return StaticAbilityType::SetBasePowerToughness;
    if (lower == "modifypowertoughness" || lower == "pump") return StaticAbilityType::ModifyPowerToughness;
    if (lower == "addkeyword") return StaticAbilityType::AddKeyword;
    if (lower == "addability") return StaticAbilityType::AddAbility;
    if (lower == "addtrigger") return StaticAbilityType::AddTrigger;
    if (lower == "gaincontrol") return StaticAbilityType::GainControl;
    if (lower == "mustattack") return StaticAbilityType::MustAttack;
    if (lower == "mustblock") return StaticAbilityType::MustBlock;
    if (lower == "cantblock") return StaticAbilityType::CantBlock;
    if (lower == "cantbetarget") return StaticAbilityType::CantBeTarget;
    if (lower == "cantbedestroyed") return StaticAbilityType::CantBeDestroyed;
    if (lower == "cantbedamaged") return StaticAbilityType::CantBeDamaged;
    if (lower == "reducecost") return StaticAbilityType::ReduceCost;
    if (lower == "cantphase") return StaticAbilityType::CantPhase;
    if (lower == "cantbecountered") return StaticAbilityType::CantBeCountered;
    return StaticAbilityType::COUNT; // invalid
}

inline const char* staticAbilityTypeToString(StaticAbilityType t) {
    switch (t) {
        case StaticAbilityType::SetColor: return "SetColor";
        case StaticAbilityType::SetType: return "SetType";
        case StaticAbilityType::SetBasePowerToughness: return "SetBasePowerToughness";
        case StaticAbilityType::ModifyPowerToughness: return "ModifyPowerToughness";
        case StaticAbilityType::AddKeyword: return "AddKeyword";
        case StaticAbilityType::AddAllCreatureKeywords: return "AddAllCreatureKeywords";
        case StaticAbilityType::AddAbility: return "AddAbility";
        case StaticAbilityType::AddTrigger: return "AddTrigger";
        case StaticAbilityType::GainControl: return "GainControl";
        case StaticAbilityType::MustAttack: return "MustAttack";
        case StaticAbilityType::MustBlock: return "MustBlock";
        case StaticAbilityType::CantBlock: return "CantBlock";
        case StaticAbilityType::CantBlockBy: return "CantBlockBy";
        case StaticAbilityType::CantBeTarget: return "CantBeTarget";
        case StaticAbilityType::CantBeTargetBy: return "CantBeTargetBy";
        case StaticAbilityType::CantBeDestroyed: return "CantBeDestroyed";
        case StaticAbilityType::CantBeEnchanted: return "CantBeEnchanted";
        case StaticAbilityType::CantBeEquipped: return "CantBeEquipped";
        case StaticAbilityType::CantBeDamaged: return "CantBeDamaged";
        case StaticAbilityType::CantBeRegenerated: return "CantBeRegenerated";
        case StaticAbilityType::CantHaveCounters: return "CantHaveCounters";
        case StaticAbilityType::CantBeSacrificed: return "CantBeSacrificed";
        case StaticAbilityType::CantBeTapped: return "CantBeTapped";
        case StaticAbilityType::ManaReplacement: return "ManaReplacement";
        case StaticAbilityType::AddsManaColors: return "AddsManaColors";
        case StaticAbilityType::CantCastSpells: return "CantCastSpells";
        case StaticAbilityType::CantCastFromZone: return "CantCastFromZone";
        case StaticAbilityType::CastWithFlash: return "CastWithFlash";
        case StaticAbilityType::ReduceCost: return "ReduceCost";
        case StaticAbilityType::SetCost: return "SetCost";
        case StaticAbilityType::CantBeBlockedBy: return "CantBeBlockedBy";
        case StaticAbilityType::CantLoseLife: return "CantLoseLife";
        case StaticAbilityType::CantGainLife: return "CantGainLife";
        case StaticAbilityType::CantChangeLifeTotal: return "CantChangeLifeTotal";
        case StaticAbilityType::CantBeCopied: return "CantBeCopied";
        case StaticAbilityType::CantBeCountered: return "CantBeCountered";
        case StaticAbilityType::CantTransform: return "CantTransform";
        case StaticAbilityType::CantPhase: return "CantPhase";
        case StaticAbilityType::CantBeExiled: return "CantBeExiled";
        case StaticAbilityType::CantBeDiscarded: return "CantBeDiscarded";
        case StaticAbilityType::MustTarget: return "MustTarget";
        default: return "Unknown";
    }
}

// StaticAbility: represents a continuous/static effect
// "Creatures you control get +1/+1", "Enchanted creature has flying", etc.
// Maps to forge.game.staticability.StaticAbility
class StaticAbility {
public:
    StaticAbility() = default;
    ~StaticAbility() = default;

    // Identity
    int getId() const { return id_; }
    void setId(int id) { id_ = id; }

    // Type
    StaticAbilityType getType() const { return type_; }
    void setType(StaticAbilityType type) { type_ = type; }

    // Host card (the card providing the static ability)
    Card* getHostCard() const { return hostCard_; }
    void setHostCard(Card* card) { hostCard_ = card; }

    // Affected card (the card receiving the effect, e.g., enchanted creature)
    Card* getAffectedCard() const { return affectedCard_; }
    void setAffectedCard(Card* card) { affectedCard_ = card; }

    // Effect card (the game piece in Command zone that represents this effect)
    Card* getEffectCard() const { return effectCard_; }
    void setEffectCard(Card* card) { effectCard_ = card; }

    // Parameters
    const std::map<std::string, std::string, std::less<>>& getParams() const { return params_; }
    void setParam(const std::string& key, const std::string& value) { params_[key] = value; }
    std::string getParam(const std::string& key) const;
    int getIntParam(const std::string& key, int defaultVal = 0) const;
    bool hasParam(const std::string& key) const;

    // Active
    bool isActive() const { return active_; }
    void setActive(bool v) { active_ = v; }

    // Intrinsic
    bool isIntrinsic() const { return intrinsic_; }
    void setIntrinsic(bool v) { intrinsic_ = v; }

    // Timestamp (layer ordering)
    long getTimestamp() const { return timestamp_; }
    void setTimestamp(long ts) { timestamp_ = ts; }

    // Layer (for applying effects in correct order)
    int getLayer() const { return layer_; }
    void setLayer(int layer) { layer_ = layer; }

    // Duration
    EffectDuration getDuration() const { return duration_; }
    void setDuration(EffectDuration d) { duration_ = d; }

    // Check if this static ability applies to a given card
    bool appliesTo(const Card* card) const;

    // Description
    std::string toString() const;

private:
    int id_ = 0;
    StaticAbilityType type_ = StaticAbilityType::AddKeyword;
    Card* hostCard_ = nullptr;
    Card* affectedCard_ = nullptr;
    Card* effectCard_ = nullptr;
    std::map<std::string, std::string, std::less<>> params_;
    bool active_ = true;
    bool intrinsic_ = true;
    long timestamp_ = 0;
    int layer_ = 0; // default, should be set
    EffectDuration duration_ = EffectDuration::Permanent;

    static int nextId_;
};

// StaticAbilityHandler: manages all active static abilities
// Maps to forge.game.staticability.StaticAbilityHandler
class StaticAbilityHandler {
public:
    explicit StaticAbilityHandler(Game* game);
    ~StaticAbilityHandler() = default;

    // Registration
    void registerStaticAbility(std::unique_ptr<StaticAbility> sa);
    void unregisterStaticAbility(StaticAbility* sa);

    // Apply all static abilities to a card (for layer system)
    void applyToCard(Card* card);

    // Reset
    void reset();
    void clearActiveAbilities();

    // Remove effects with a specific duration
    void cleanByDuration(EffectDuration duration);

    // Get active abilities
    const std::vector<std::unique_ptr<StaticAbility>>& getActiveAbilities() const { return activeAbilities_; }

    // Debug
    std::string toString() const;

private:
    Game* game_;
    std::vector<std::unique_ptr<StaticAbility>> activeAbilities_;
};

} // namespace forge
