#pragma once

#include "core/ManaCost.h"
#include <vector>
#include <string>

namespace forge {

// Cost part types
enum class CostPartType {
    Mana,           // Mana payment
    Tap,            // Tap source card
    Untap,          // Untap source card
    Sacrifice,      // Sacrifice a card
    Exile,          // Exile from various zones
    Discard,        // Discard from hand
    PayLife,        // Pay life
    GainLife,       // Gain life (positive cost, e.g. Nourishing Shoal)
    Return,         // Return card to hand
    Reveal,         // Reveal cards
    TapType,        // Tap N creatures of type
    UntapType,      // Untap N creatures of type
    ChooseColor,    // Choose a color
    ChooseType,     // Choose a creature type
    Exert,         // Exert a creature
    Enlist,        // Enlist a creature
    RemoveCounter,  // Remove counter from own card
    Mill,           // Mill cards from library
    Draw,           // Draw cards (cost)
    FlipCoin,       // Flip a coin
    RollDice,       // Roll a die
    Damage,         // Deal damage to self
    Forage,        // Exile 3 cards from graveyard
    PutCardToLib,   // Put card on library
    GainControl,    // Give opponent control
    Unattach,       // Unattach equipment
    CollectEvidence,// Exile cards until total CMC threshold
};

inline const char* costPartTypeToString(CostPartType t) {
    switch (t) {
        case CostPartType::Mana: return "Mana";
        case CostPartType::Tap: return "Tap";
        case CostPartType::Untap: return "Untap";
        case CostPartType::Sacrifice: return "Sacrifice";
        case CostPartType::Exile: return "Exile";
        case CostPartType::Discard: return "Discard";
        case CostPartType::PayLife: return "PayLife";
        case CostPartType::GainLife: return "GainLife";
        case CostPartType::Return: return "Return";
        case CostPartType::Reveal: return "Reveal";
        case CostPartType::TapType: return "TapType";
        case CostPartType::UntapType: return "UntapType";
        case CostPartType::ChooseColor: return "ChooseColor";
        case CostPartType::ChooseType: return "ChooseType";
        case CostPartType::Exert: return "Exert";
        case CostPartType::Enlist: return "Enlist";
        case CostPartType::RemoveCounter: return "RemoveCounter";
        case CostPartType::Mill: return "Mill";
        case CostPartType::Draw: return "Draw";
        case CostPartType::FlipCoin: return "FlipCoin";
        case CostPartType::RollDice: return "RollDice";
        case CostPartType::Damage: return "Damage";
        case CostPartType::Forage: return "Forage";
        case CostPartType::PutCardToLib: return "PutCardToLib";
        case CostPartType::GainControl: return "GainControl";
        case CostPartType::Unattach: return "Unattach";
        case CostPartType::CollectEvidence: return "CollectEvidence";
        default: return "Unknown";
    }
}

// CostPart: one component of a cost
struct CostPart {
    CostPartType type;
    std::string amount;      // e.g., "1", "X", "3"
    std::string cardType;    // e.g., "Creature", "Artifact" for sacrifice/exile

    CostPart() : type(CostPartType::Mana) {}
    CostPart(CostPartType t, const std::string& amt = "", const std::string& ct = "")
        : type(t), amount(amt), cardType(ct) {}
};

// Cost: ordered list of cost parts to play an ability
// Maps to forge.game.cost.Cost
class Cost {
public:
    Cost() = default;

    // Mana cost
    void setManaCost(const ManaCost& mc) { manaCost_ = mc; hasMana_ = true; }
    const ManaCost& getManaCost() const { return manaCost_; }
    ManaCost& getManaCostMutable() { return manaCost_; }
    bool hasManaCost() const { return hasMana_; }
    bool hasNoManaCost() const { return !hasMana_; }
    bool hasX() const { return hasX_; }
    void setHasX(bool v) { hasX_ = v; }

    // Tap cost
    void setTapCost(bool tap) { tapCost_ = tap; }
    bool hasTapCost() const { return tapCost_; }

    // Other cost parts
    void addCostPart(const CostPart& part) { costParts_.push_back(part); }
    const std::vector<CostPart>& getCostParts() const { return costParts_; }

    // Payment state
    void setXPaid(int x) { xPaid_ = x; }
    int getXPaid() const { return xPaid_; }
    void setPaidLife(int life) { paidLife_ = life; }
    int getPaidLife() const { return paidLife_; }

    // Total mana
    ManaCost getTotalMana() const { return manaCost_; }

    // Description
    std::string toString() const;

    // Payment check/execution
    bool canPay(class Player* player, class SpellAbility* sa) const;
    void pay(class Player* player, class SpellAbility* sa);

private:
    ManaCost manaCost_;
    bool hasMana_ = false;
    bool hasX_ = false;
    bool tapCost_ = false;
    std::vector<CostPart> costParts_;
    int xPaid_ = 0;
    int paidLife_ = 0;
};

} // namespace forge
