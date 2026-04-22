#pragma once

#include "core/MagicColor.h"
#include "core/ManaCost.h"
#include "core/CardType.h"
#include "core/CardEnums.h"
#include <string>
#include <vector>
#include <map>

namespace forge {

// Forward declarations
class Card;

// CardState: holds characteristics of a card in a particular state (face)
// Maps to forge.game.card.CardState
class CardState {
public:
    CardState(Card* card, CardStateName name = CardStateName::Original);
    ~CardState() = default;

    // Identity
    const std::string& getName() const { return name_; }
    void setName(const std::string& name) { name_ = name; }

    CardStateName getStateName() const { return stateName_; }

    // Type
    const CardType& getType() const { return type_; }
    CardType& getType() { return type_; }
    void setType(const CardType& t) { type_ = t; }

    // Mana cost
    const ManaCost& getManaCost() const { return manaCost_; }
    void setManaCost(const ManaCost& mc) { manaCost_ = mc; }

    // Color
    const ColorSet& getColor() const { return color_; }
    void setColor(const ColorSet& c) { color_ = c; }

    // Oracle text
    const std::string& getOracleText() const { return oracleText_; }
    void setOracleText(const std::string& text) { oracleText_ = text; }

    // Flavor name (display override)
    const std::string& getFlavorName() const { return flavorName_; }
    void setFlavorName(const std::string& name) { flavorName_ = name; }

    // Power / Toughness
    int getBasePower() const { return basePower_; }
    void setBasePower(int p) { basePower_ = p; }
    int getBaseToughness() const { return baseToughness_; }
    void setBaseToughness(int t) { baseToughness_ = t; }

    const std::string& getBasePowerString() const { return basePowerString_; }
    void setBasePowerString(const std::string& s) { basePowerString_ = s; }
    const std::string& getBaseToughnessString() const { return baseToughnessString_; }
    void setBaseToughnessString(const std::string& s) { baseToughnessString_ = s; }

    bool hasPT() const { return !basePowerString_.empty() || basePower_ != 0 ||
                                 !baseToughnessString_.empty() || baseToughness_ != 0; }

    // Loyalty (planeswalkers)
    const std::string& getBaseLoyalty() const { return baseLoyalty_; }
    void setBaseLoyalty(const std::string& l) { baseLoyalty_ = l; }
    bool hasLoyalty() const { return !baseLoyalty_.empty(); }

    // Defense (battles)
    const std::string& getBaseDefense() const { return baseDefense_; }
    void setBaseDefense(const std::string& d) { baseDefense_ = d; }
    bool hasDefense() const { return !baseDefense_.empty(); }

    // Keywords
    const std::vector<std::string>& getKeywords() const { return keywords_; }
    void addKeyword(const std::string& kw) { keywords_.push_back(kw); }
    bool hasKeyword(const std::string& kw) const;
    void clearKeywords() { keywords_.clear(); }

    // Abilities (raw script strings, will be parsed into SpellAbility later)
    const std::vector<std::string>& getAbilities() const { return abilities_; }
    void addAbility(const std::string& ab) { abilities_.push_back(ab); }

    // Triggers
    const std::vector<std::string>& getTriggers() const { return triggers_; }
    void addTrigger(const std::string& t) { triggers_.push_back(t); }

    // Static abilities
    const std::vector<std::string>& getStaticAbilities() const { return staticAbilities_; }
    void addStaticAbility(const std::string& s) { staticAbilities_.push_back(s); }

    // Replacement effects
    const std::vector<std::string>& getReplacementEffects() const { return replacements_; }
    void addReplacementEffect(const std::string& r) { replacements_.push_back(r); }

    // Script variables
    const std::map<std::string, std::string, std::less<>>& getSVars() const { return svars_; }
    void setSVar(const std::string& name, const std::string& value) { svars_[name] = value; }
    std::string getSVar(const std::string& name) const;
    bool hasSVar(const std::string& name) const;

    // Image key
    const std::string& getImageKey() const { return imageKey_; }
    void setImageKey(const std::string& key) { imageKey_ = key; }

    // Rarity
    CardRarity getRarity() const { return rarity_; }
    void setRarity(CardRarity r) { rarity_ = r; }

    // Set code
    const std::string& getSetCode() const { return setCode_; }
    void setSetCode(const std::string& code) { setCode_ = code; }

    // Card reference
    Card* getCard() const { return card_; }

    // Copy from another state
    void copyFrom(const CardState& source);

    // Check if state is empty/default
    bool isEmpty() const { return name_.empty() && type_.isEmpty(); }

    // Full display
    std::string toString() const;

private:
    Card* card_;
    CardStateName stateName_;

    std::string name_;
    CardType type_;
    ManaCost manaCost_;
    ColorSet color_;
    std::string oracleText_;
    std::string flavorName_;

    int basePower_ = 0;
    int baseToughness_ = 0;
    std::string basePowerString_;
    std::string baseToughnessString_;
    std::string baseLoyalty_;
    std::string baseDefense_;

    std::vector<std::string> keywords_;
    std::vector<std::string> abilities_;
    std::vector<std::string> triggers_;
    std::vector<std::string> staticAbilities_;
    std::vector<std::string> replacements_;

    std::map<std::string, std::string, std::less<>> svars_;

    std::string imageKey_;
    CardRarity rarity_ = CardRarity::Unknown;
    std::string setCode_;
};

} // namespace forge
