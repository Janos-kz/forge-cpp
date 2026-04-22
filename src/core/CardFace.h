#pragma once

#include "core/MagicColor.h"
#include "core/ManaCost.h"
#include "core/CardType.h"
#include "core/CardEnums.h"

#include <string>
#include <vector>
#include <map>
#include <unordered_map>

namespace forge {

// CardFace: represents one face/side of a card
// A CardRules can have 1-7 faces (for multi-faced cards)
class CardFace {
public:
    CardFace() = default;

    // Identity
    const std::string& getName() const { return name_; }
    void setName(const std::string& name) { name_ = name; }

    const std::string& getFlavorName() const { return flavorName_; }
    void setFlavorName(const std::string& name) { flavorName_ = name; }

    // Type
    const CardType& getType() const { return type_; }
    CardType& getTypeMutable() { return type_; }
    void setType(const CardType& t) { type_ = t; }

    // Mana cost
    const ManaCost& getManaCost() const { return manaCost_; }
    void setManaCost(const ManaCost& mc) { manaCost_ = mc; }

    // Colors
    const ColorSet& getColor() const { return color_; }
    void setColor(const ColorSet& c) { color_ = c; }
    bool hasExplicitColor() const { return hasExplicitColor_; }
    void setHasExplicitColor(bool v) { hasExplicitColor_ = v; }

    // Power / Toughness
    const std::string& getPower() const { return power_; }
    void setPower(const std::string& p) { power_ = p; }
    const std::string& getToughness() const { return toughness_; }
    void setToughness(const std::string& t) { toughness_ = t; }
    bool hasPT() const { return !power_.empty() || !toughness_.empty(); }

    // Loyalty (for planeswalkers)
    const std::string& getInitialLoyalty() const { return loyalty_; }
    void setInitialLoyalty(const std::string& l) { loyalty_ = l; }
    bool hasLoyalty() const { return !loyalty_.empty(); }

    // Defense (for battles)
    const std::string& getDefense() const { return defense_; }
    void setDefense(const std::string& d) { defense_ = d; }
    bool hasDefense() const { return !defense_.empty(); }

    // Attraction lights (1-6)
    int getAttractionLights() const { return attractionLights_; }
    void setAttractionLights(int l) { attractionLights_ = l; }

    // Oracle text (for display)
    const std::string& getOracleText() const { return oracleText_; }
    void setOracleText(const std::string& t) { oracleText_ = t; }

    // Keywords (K: lines)
    const std::vector<std::string>& getKeywords() const { return keywords_; }
    void addKeyword(const std::string& kw) { keywords_.push_back(kw); }

    // Abilities (A: lines) - raw ability strings
    const std::vector<std::string>& getAbilities() const { return abilities_; }
    void addAbility(const std::string& ab) { abilities_.push_back(ab); }

    // Triggers (T: lines)
    const std::vector<std::string>& getTriggers() const { return triggers_; }
    void addTrigger(const std::string& t) { triggers_.push_back(t); }

    // Static abilities (S: lines)
    const std::vector<std::string>& getStaticAbilities() const { return staticAbilities_; }
    void addStaticAbility(const std::string& s) { staticAbilities_.push_back(s); }

    // Replacement effects (R: lines)
    const std::vector<std::string>& getReplacements() const { return replacements_; }
    void addReplacement(const std::string& r) { replacements_.push_back(r); }

    // Draft actions
    const std::vector<std::string>& getDraftActions() const { return draftActions_; }
    void addDraftAction(const std::string& d) { draftActions_.push_back(d); }

    // Non-ability text
    const std::vector<std::string>& getNonAbilityText() const { return nonAbilityText_; }
    void addNonAbilityText(const std::string& t) { nonAbilityText_.push_back(t); }

    // Script Variables (SVar:Name=Value)
    const std::map<std::string, std::string, std::less<>>& getSVars() const { return svars_; }
    void setSVar(const std::string& name, const std::string& value) { svars_[name] = value; }
    std::string getSVar(const std::string& name) const {
        auto it = svars_.find(name);
        return (it != svars_.end()) ? it->second : "";
    }
    bool hasSVar(const std::string& name) const { return svars_.count(name) > 0; }

    // Artist
    const std::string& getArtist() const { return artist_; }
    void setArtist(const std::string& a) { artist_ = a; }

    // AI hints
    void addAiHint(const std::string& h) { aiHints_.push_back(h); }

    // Full type line for display
    std::string getFullTypeLine() const { return type_.toString(); }

    // Functional variant support (e.g., Attractions with different lights)
    const std::map<std::string, CardFace>& getFunctionalVariants() const { return functionalVariants_; }
    void addFunctionalVariant(const std::string& name, const CardFace& face) {
        functionalVariants_[name] = face;
    }

    bool isEmpty() const {
        return name_.empty() && type_.isEmpty() && manaCost_.isEmpty();
    }

private:
    std::string name_;
    std::string flavorName_;
    CardType type_;
    ManaCost manaCost_;
    ColorSet color_;
    bool hasExplicitColor_ = false;

    std::string power_;
    std::string toughness_;
    std::string loyalty_;
    std::string defense_;
    std::string artist_;
    int attractionLights_ = 0;

    std::string oracleText_;

    std::vector<std::string> keywords_;
    std::vector<std::string> abilities_;
    std::vector<std::string> triggers_;
    std::vector<std::string> staticAbilities_;
    std::vector<std::string> replacements_;
    std::vector<std::string> draftActions_;
    std::vector<std::string> nonAbilityText_;
    std::vector<std::string> aiHints_;

    // Case-insensitive map for SVar lookups
    std::map<std::string, std::string, std::less<>> svars_;

    // Functional variants (e.g., Attraction lights)
    std::map<std::string, CardFace> functionalVariants_;
};

} // namespace forge
