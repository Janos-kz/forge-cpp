#pragma once

#include <vector>
#include <string>
#include <map>

namespace forge {

// Forward declarations
class Card;
class Player;
class SpellAbility;

// TargetChoices: holds the chosen targets for a SpellAbility
// Maps to forge.game.spellability.TargetChoices
class TargetChoices {
public:
    TargetChoices() = default;

    // Card targets
    void addTargetCard(Card* card) { targetCards_.push_back(card); }
    const std::vector<Card*>& getTargetCards() const { return targetCards_; }
    Card* getFirstTargetedCard() const { return targetCards_.empty() ? nullptr : targetCards_[0]; }

    // Player targets
    void addTargetPlayer(Player* player) { targetPlayers_.push_back(player); }
    const std::vector<Player*>& getTargetPlayers() const { return targetPlayers_; }
    Player* getFirstTargetedPlayer() const { return targetPlayers_.empty() ? nullptr : targetPlayers_[0]; }

    // SpellAbility targets (for countering etc.)
    void addTargetSA(SpellAbility* sa) { targetSAs_.push_back(sa); }
    const std::vector<SpellAbility*>& getTargetSAs() const { return targetSAs_; }

    // Divided values (for assigning damage/counters among targets)
    void addDividedAllocation(Card* target, int amount) { dividedMap_[target] = amount; }
    int getDividedValue(Card* target) const {
        auto it = dividedMap_.find(target);
        return (it != dividedMap_.end()) ? it->second : 0;
    }
    int getTotalDividedValue() const {
        int total = 0;
        for (const auto& [card, amount] : dividedMap_) total += amount;
        return total;
    }

    bool hasTargets() const {
        return !targetCards_.empty() || !targetPlayers_.empty() || !targetSAs_.empty();
    }
    int size() const { return targetCards_.size() + targetPlayers_.size() + targetSAs_.size(); }

    // Targeting type checks
    bool isTargetingCard() const { return !targetCards_.empty(); }
    bool isTargetingPlayer() const { return !targetPlayers_.empty(); }

    // Target validation: check if all targets are still legal
    // A target is illegal if: it's null, phased out, or in an unexpected zone
    bool hasLegalTargets() const;
    void removeBadTargets();

    std::string toString() const;

private:
    std::vector<Card*> targetCards_;
    std::vector<Player*> targetPlayers_;
    std::vector<SpellAbility*> targetSAs_;
    std::map<Card*, int> dividedMap_; // target -> divided amount
};

} // namespace forge
