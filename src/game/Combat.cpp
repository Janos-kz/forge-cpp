#include "game/Combat.h"
#include "game/Card.h"
#include "game/Player.h"
#include "game/action/GameAction.h"

namespace forge {

Combat::Combat(Player* attackingPlayer)
    : attackingPlayer_(attackingPlayer) {}

// ============================================================================
// Attacker management
// ============================================================================

void Combat::addAttacker(Card* attacker, GameEntity* defender) {
    if (!attacker || !defender) return;
    attackers_.push_back(attacker);
    attackerDefenderMap_[attacker] = defender;
}

void Combat::removeAttacker(Card* attacker) {
    if (!attacker) return;

    auto it = std::find(attackers_.begin(), attackers_.end(), attacker);
    if (it != attackers_.end()) {
        attackers_.erase(it);
    }
    attackerDefenderMap_.erase(attacker);

    // Also remove all blocker assignments for this attacker
    blockMap_.erase(attacker);
}

bool Combat::isAttacking(Card* attacker) const {
    return std::find(attackers_.begin(), attackers_.end(), attacker) != attackers_.end();
}

bool Combat::isAttacking(Card* attacker, GameEntity* defender) const {
    auto it = attackerDefenderMap_.find(attacker);
    if (it == attackerDefenderMap_.end()) return false;
    return it->second == defender;
}

GameEntity* Combat::getDefenderByAttacker(Card* attacker) const {
    auto it = attackerDefenderMap_.find(attacker);
    return (it != attackerDefenderMap_.end()) ? it->second : nullptr;
}

Player* Combat::getDefenderPlayerByAttacker(Card* attacker) const {
    GameEntity* defender = getDefenderByAttacker(attacker);
    if (!defender) return nullptr;
    // If the defender is a player, return it directly
    // If it's a planeswalker/battle card, return its controller
    // For now, assume defender is always a Player*
    return dynamic_cast<Player*>(defender);
}

std::vector<Card*> Combat::getAttackersOf(GameEntity* defender) const {
    std::vector<Card*> result;
    for (const auto& [attacker, def] : attackerDefenderMap_) {
        if (def == defender) {
            result.push_back(attacker);
        }
    }
    return result;
}

std::vector<GameEntity*> Combat::getDefenders() const {
    std::set<GameEntity*> unique;
    for (const auto& [attacker, defender] : attackerDefenderMap_) {
        unique.insert(defender);
    }
    return std::vector<GameEntity*>(unique.begin(), unique.end());
}

std::vector<Player*> Combat::getDefendingPlayers() const {
    std::set<Player*> unique;
    for (const auto& [attacker, defender] : attackerDefenderMap_) {
        if (auto* p = dynamic_cast<Player*>(defender)) {
            unique.insert(p);
        }
    }
    return std::vector<Player*>(unique.begin(), unique.end());
}

// ============================================================================
// Blocker management
// ============================================================================

void Combat::addBlocker(Card* attacker, Card* blocker) {
    if (!attacker || !blocker) return;
    blockMap_.insert({attacker, blocker});
    reverseBlockMap_.insert({blocker, attacker});
}

void Combat::removeBlocker(Card* attacker, Card* blocker) {
    // Remove from blockMap
    auto range = blockMap_.equal_range(attacker);
    for (auto it = range.first; it != range.second; ++it) {
        if (it->second == blocker) {
            blockMap_.erase(it);
            break;
        }
    }

    // Remove from reverseBlockMap
    auto rrange = reverseBlockMap_.equal_range(blocker);
    for (auto it = rrange.first; it != rrange.second; ++it) {
        if (it->second == attacker) {
            reverseBlockMap_.erase(it);
            break;
        }
    }
}

void Combat::removeBlockerFromAll(Card* blocker) {
    // Collect all attackers this blocker is blocking
    std::vector<Card*> attackersToClean;
    auto range = reverseBlockMap_.equal_range(blocker);
    for (auto it = range.first; it != range.second; ++it) {
        attackersToClean.push_back(it->second);
    }
    reverseBlockMap_.erase(blocker);

    for (auto* attacker : attackersToClean) {
        auto arange = blockMap_.equal_range(attacker);
        for (auto it = arange.first; it != arange.second; ++it) {
            if (it->second == blocker) {
                blockMap_.erase(it);
                break;
            }
        }
    }
}

bool Combat::isBlocked(Card* attacker) const {
    return blockMap_.count(attacker) > 0;
}

bool Combat::isBlocking(Card* blocker) const {
    return reverseBlockMap_.count(blocker) > 0;
}

bool Combat::isUnblocked(Card* attacker) const {
    return isAttacking(attacker) && !isBlocked(attacker);
}

std::vector<Card*> Combat::getBlockers(Card* attacker) const {
    std::vector<Card*> result;
    auto range = blockMap_.equal_range(attacker);
    for (auto it = range.first; it != range.second; ++it) {
        result.push_back(it->second);
    }
    return result;
}

std::vector<Card*> Combat::getAttackersBlockedBy(Card* blocker) const {
    std::vector<Card*> result;
    auto range = reverseBlockMap_.equal_range(blocker);
    for (auto it = range.first; it != range.second; ++it) {
        result.push_back(it->second);
    }
    return result;
}

std::vector<Card*> Combat::getAllBlockers() const {
    std::set<Card*> unique;
    for (const auto& [attacker, blocker] : blockMap_) {
        unique.insert(blocker);
    }
    return std::vector<Card*>(unique.begin(), unique.end());
}

std::vector<Card*> Combat::getUnblockedAttackers() const {
    std::vector<Card*> result;
    for (auto* attacker : attackers_) {
        if (!isBlocked(attacker)) {
            result.push_back(attacker);
        }
    }
    return result;
}

// ============================================================================
// Combat lifecycle
// ============================================================================

void Combat::clearAttackers() {
    attackers_.clear();
    attackerDefenderMap_.clear();
    blockMap_.clear();
    reverseBlockMap_.clear();
}

void Combat::endCombat() {
    clearAttackers();
}

std::string Combat::toString() const {
    std::string result = "Combat by " + attackingPlayer_->getName();
    result += " (" + std::to_string(attackers_.size()) + " attackers)";
    for (auto* attacker : attackers_) {
        result += "\n  " + attacker->getName();
        if (isBlocked(attacker)) {
            auto blockers = getBlockers(attacker);
            result += " blocked by";
            for (auto* blocker : blockers) {
                result += " " + blocker->getName();
            }
        } else {
            result += " unblocked";
        }
    }
    return result;
}

void Combat::assignCombatDamage(bool firstStrike, GameAction& action) {
    // Attackers deal damage
    for (auto* attacker : attackers_) {
        bool hasFS = attacker->getCurrentState().hasKeyword("First Strike");
        bool hasDS = attacker->getCurrentState().hasKeyword("Double Strike");

        // Determine if this attacker deals damage in this step
        if (firstStrike) {
            if (!hasFS && !hasDS) continue;
        } else {
            if (hasFS) continue; // already dealt first strike damage
        }

        int power = attacker->getNetPower();
        if (power <= 0) continue;

        Player* defender = getDefenderPlayerByAttacker(attacker);

        if (isBlocked(attacker)) {
            auto blockers = getBlockers(attacker);
            if (blockers.empty()) continue;

            // Split damage equally among blockers
            int numBlockers = static_cast<int>(blockers.size());
            int perBlocker = power / numBlockers;
            int remainder = power % numBlockers;

            int totalBlockerToughness = 0;
            for (int i = 0; i < numBlockers; i++) {
                int dmg = perBlocker + (i < remainder ? 1 : 0);
                if (dmg > 0) {
                    action.dealDamage(attacker, blockers[i], dmg, true, nullptr);
                }
                totalBlockerToughness += blockers[i]->getNetToughness();
            }

            // Trample: excess damage beyond lethal goes to defending player
            if (attacker->getCurrentState().hasKeyword("Trample") && defender) {
                int excess = power - totalBlockerToughness;
                if (excess > 0) {
                    action.dealDamageToPlayer(attacker, defender, excess, true, nullptr);
                }
            }
        } else {
            // Unblocked: deal full power to defending player
            if (defender) {
                action.dealDamageToPlayer(attacker, defender, power, true, nullptr);
            }
        }
    }

    // Blockers deal damage to their attackers
    for (auto* attacker : attackers_) {
        bool hasFS = attacker->getCurrentState().hasKeyword("First Strike");
        bool hasDS = attacker->getCurrentState().hasKeyword("Double Strike");

        // Check if this attacker should receive blocker damage in this step
        if (firstStrike) {
            if (!hasFS && !hasDS) continue;
        } else {
            if (hasFS) continue;
        }

        auto blockers = getBlockers(attacker);
        for (auto* blocker : blockers) {
            int blockerPower = blocker->getNetPower();
            if (blockerPower > 0) {
                action.dealDamage(blocker, attacker, blockerPower, true, nullptr);
            }
        }
    }
}

} // namespace forge
