#pragma once

#include "game/ability/ApiType.h"
#include "game/spellability/Cost.h"
#include "game/spellability/TargetChoices.h"
#include "game/GameEntity.h"

#include <string>
#include <map>
#include <vector>
#include <memory>

namespace forge {

// Forward declarations
class Card;
class Player;
class Game;
class SpellAbility;

// SA types
enum class SpellAbilityType {
    Spell,              // Cast from hand
    Ability,            // Ability on a card in play
    AbilityActivated,   // Activated ability
    AbilityStatic,      // Static ability (e.g., Enchant)
    AbilityTriggered,   // Triggered ability
    LandAbility,        // Playing a land
    SubAbility          // Sub-effect (chained)
};

inline const char* saTypeToString(SpellAbilityType t) {
    switch (t) {
        case SpellAbilityType::Spell: return "Spell";
        case SpellAbilityType::Ability: return "Ability";
        case SpellAbilityType::AbilityActivated: return "AbilityActivated";
        case SpellAbilityType::AbilityStatic: return "AbilityStatic";
        case SpellAbilityType::AbilityTriggered: return "AbilityTriggered";
        case SpellAbilityType::LandAbility: return "LandAbility";
        case SpellAbilityType::SubAbility: return "SubAbility";
        default: return "Unknown";
    }
}

// Alternative cost types
enum class AlternativeCost {
    None = 0,
    Awaken, Bestow, Blitz, Dash, Disturb, Emerge, Escape, Evoke,
    Flashback, Foretold, Impending, Madness, Mayhem, Mutate,
    Overload, Prowl, Plotted, Sneak, Surge, Warp
};

// SpellAbility: represents a playable ability or spell
// Maps to forge.game.spellability.SpellAbility
class SpellAbility : public GameEntity {
public:
    SpellAbility() = default;
    ~SpellAbility() override = default;

    // GameEntity
    Game* getGame() override { return game_; }
    GameEntityView* getView() override;
    int addDamageAfterPrevention(int, int, bool) override { return 0; }

    // Identity
    int getId() const { return id_; }
    void setId(int id) { id_ = id; }

    // Source card
    Card* getHostCard() const { return hostCard_; }
    void setHostCard(Card* card) { hostCard_ = card; }

    // Effect type
    ApiType getApi() const { return api_; }
    void setApi(ApiType api) { api_ = api; }

    // Ability type
    SpellAbilityType getSpellAbilityType() const { return saType_; }
    void setSpellAbilityType(SpellAbilityType t) { saType_ = t; }

    // Cost
    Cost& getPayCosts() { return payCosts_; }
    const Cost& getPayCosts() const { return payCosts_; }
    void setPayCosts(const Cost& cost) { payCosts_ = cost; }

    // Activating player
    Player* getActivatingPlayer() const { return activatingPlayer_; }
    void setActivatingPlayer(Player* p) { activatingPlayer_ = p; }

    // Description
    const std::string& getDescription() const { return description_; }
    void setDescription(const std::string& desc) { description_ = desc; }

    // Stack description (what appears on the stack)
    const std::string& getStackDescription() const { return stackDescription_; }
    void setStackDescription(const std::string& desc) { stackDescription_ = desc; }

    // Targets
    TargetChoices& getTargets() { return targetChoices_; }
    const TargetChoices& getTargets() const { return targetChoices_; }
    bool usesTargeting() const { return usesTargeting_; }
    void setUsesTargeting(bool v) { usesTargeting_ = v; }

    // Sub-ability chain (for effects with multiple parts)
    SpellAbility* getSubAbility() const { return subAbility_.get(); }
    void setSubAbility(std::unique_ptr<SpellAbility> sa) { subAbility_ = std::move(sa); }

    // Parameters (key-value from card script)
    const std::map<std::string, std::string, std::less<>>& getParams() const { return params_; }
    void setParam(const std::string& key, const std::string& value) { params_[key] = value; }
    std::string getParam(const std::string& key) const;
    std::string getParam(const std::string& key, const std::string& defaultVal) const;
    int getIntParam(const std::string& key, int defaultVal = 0) const;
    bool hasParam(const std::string& key) const;

    // SVar references
    void setSVar(const std::string& key, const std::string& value) { svars_[key] = value; }
    std::string getSVar(const std::string& key) const;

    // Flags
    bool isSpell() const { return saType_ == SpellAbilityType::Spell; }
    bool isAbility() const { return saType_ == SpellAbilityType::Ability ||
                                  saType_ == SpellAbilityType::AbilityActivated ||
                                  saType_ == SpellAbilityType::AbilityStatic ||
                                  saType_ == SpellAbilityType::AbilityTriggered; }
    bool isActivatedAbility() const { return saType_ == SpellAbilityType::AbilityActivated; }
    bool isTrigger() const { return saType_ == SpellAbilityType::AbilityTriggered; }
    bool isLandAbility() const { return saType_ == SpellAbilityType::LandAbility; }
    bool isManaAbility() const { return isManaAbility_; }
    void setManaAbility(bool v) { isManaAbility_ = v; }

    bool isOptionalTrigger() const { return optionalTrigger_; }
    void setOptionalTrigger(bool v) { optionalTrigger_ = v; }

    bool isCopied() const { return copied_; }
    void setCopied(bool v) { copied_ = v; }

    // Alternative cost
    AlternativeCost getAlternativeCost() const { return altCost_; }
    void setAlternativeCost(AlternativeCost ac) { altCost_ = ac; }

    // Sorcery speed
    bool isSorcerySpeed() const { return sorcerySpeed_; }
    void setSorcerySpeed(bool v) { sorcerySpeed_ = v; }

    // Timing check placeholder
    bool canCastTiming(Player* player) const;

    // Deep copy (needed for adding to stack — SA is non-copyable due to unique_ptr)
    std::unique_ptr<SpellAbility> clone() const;

    std::string toString() const;

private:
    Game* game_ = nullptr;
    int id_ = 0;
    Card* hostCard_ = nullptr;
    ApiType api_ = ApiType::Effect;
    SpellAbilityType saType_ = SpellAbilityType::Spell;
    Cost payCosts_;
    Player* activatingPlayer_ = nullptr;
    std::string description_;
    std::string stackDescription_;
    TargetChoices targetChoices_;
    bool usesTargeting_ = false;
    std::unique_ptr<SpellAbility> subAbility_;
    std::map<std::string, std::string, std::less<>> params_;
    std::map<std::string, std::string, std::less<>> svars_;
    bool isManaAbility_ = false;
    bool optionalTrigger_ = false;
    bool copied_ = false;
    bool sorcerySpeed_ = true;
    AlternativeCost altCost_ = AlternativeCost::None;
};

} // namespace forge
