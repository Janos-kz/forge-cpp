#include "game/GameEntity.h"

namespace forge {

int GameEntity::getCounters(int counterType) const {
    auto it = counters_.find(counterType);
    return (it != counters_.end()) ? it->second : 0;
}

void GameEntity::setCounter(int counterType, int amount) {
    if (amount <= 0) {
        counters_.erase(counterType);
    } else {
        counters_[counterType] = amount;
    }
}

void GameEntity::addDamageReceived(int amount, bool isCombat) {
    damageReceivedThisTurn_.emplace_back(amount, isCombat);
}

int GameEntity::getTotalDamageReceivedThisTurn() const {
    int total = 0;
    for (const auto& [amount, isCombat] : damageReceivedThisTurn_) {
        total += amount;
    }
    return total;
}

int GameEntity::getCombatDamageReceivedThisTurn() const {
    int total = 0;
    for (const auto& [amount, isCombat] : damageReceivedThisTurn_) {
        if (isCombat) total += amount;
    }
    return total;
}

void GameEntity::removeAttachedCard(int cardId) {
    auto it = std::find(attachedCardIds_.begin(), attachedCardIds_.end(), cardId);
    if (it != attachedCardIds_.end()) {
        attachedCardIds_.erase(it);
    }
}

} // namespace forge
