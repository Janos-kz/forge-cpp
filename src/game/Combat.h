#pragma once

#include <vector>
#include <map>
#include <set>
#include "game/GameEntity.h"

namespace forge {

// Forward declarations
class Card;
class Player;
class Game;
class GameAction;

// Combat: represents a single combat during a turn
// Maps to forge.game.combat.Combat
class Combat {
public:
    explicit Combat(Player* attackingPlayer);
    ~Combat() = default;

    Player* getAttackingPlayer() const { return attackingPlayer_; }

    // Attacker management
    void addAttacker(Card* attacker, GameEntity* defender);
    void removeAttacker(Card* attacker);

    bool isAttacking(Card* attacker) const;
    bool isAttacking(Card* attacker, GameEntity* defender) const;
    GameEntity* getDefenderByAttacker(Card* attacker) const;
    Player* getDefenderPlayerByAttacker(Card* attacker) const;

    const std::vector<Card*>& getAttackers() const { return attackers_; }
    std::vector<Card*> getAttackersOf(GameEntity* defender) const;
    std::vector<GameEntity*> getDefenders() const;
    std::vector<Player*> getDefendingPlayers() const;

    // Blocker management
    void addBlocker(Card* attacker, Card* blocker);
    void removeBlocker(Card* attacker, Card* blocker);
    void removeBlockerFromAll(Card* blocker);

    bool isBlocked(Card* attacker) const;
    bool isBlocking(Card* blocker) const;
    bool isUnblocked(Card* attacker) const;
    std::vector<Card*> getBlockers(Card* attacker) const;
    std::vector<Card*> getAttackersBlockedBy(Card* blocker) const;
    std::vector<Card*> getAllBlockers() const;
    std::vector<Card*> getUnblockedAttackers() const;

    // Combat state
    bool hasAttackers() const { return !attackers_.empty(); }
    void clearAttackers();
    void endCombat();

    // Damage assignment
    void assignCombatDamage(bool firstStrike, GameAction& action);

    std::string toString() const;

private:
    Player* attackingPlayer_;
    std::vector<Card*> attackers_;
    std::map<Card*, GameEntity*> attackerDefenderMap_; // attacker -> what it's attacking
    std::multimap<Card*, Card*> blockMap_;            // attacker -> blockers
    std::multimap<Card*, Card*> reverseBlockMap_;     // blocker -> attackers it's blocking
};

} // namespace forge
