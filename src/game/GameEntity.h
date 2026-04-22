#pragma once

#include <string>
#include <map>
#include <vector>
#include <cstdint>

namespace forge {

// Forward declarations
class Game;
class GameEntityView;

// Base class for all game entities (Player, Card)
// Maps to forge.game.GameEntity
class GameEntity {
public:
    GameEntity() = default;
    virtual ~GameEntity() = default;

    // Identity
    int getId() const { return id_; }
    void setId(int id) { id_ = id; }

    const std::string& getName() const { return name_; }
    void setName(const std::string& name) { name_ = name; }

    // Counters (P1P1, LOYALTY, etc.)
    int getCounters(int counterType) const;
    void setCounter(int counterType, int amount);
    bool hasCounters() const { return !counters_.empty(); }
    const std::map<int, int>& getCounters() const { return counters_; }
    void clearCounters() { counters_.clear(); }

    // Damage received this turn
    void addDamageReceived(int amount, bool isCombat);
    int getTotalDamageReceivedThisTurn() const;
    int getCombatDamageReceivedThisTurn() const;
    void resetDamageReceived() { damageReceivedThisTurn_.clear(); }

    // Attached cards
    const std::vector<int>& getAttachedCardIds() const { return attachedCardIds_; }
    void addAttachedCard(int cardId) { attachedCardIds_.push_back(cardId); }
    void removeAttachedCard(int cardId);
    bool hasAttachedCards() const { return !attachedCardIds_.empty(); }

    // Abstract interface
    virtual Game* getGame() = 0;
    virtual GameEntityView* getView() = 0;
    virtual int addDamageAfterPrevention(int amount, int sourceCardId, bool isCombat) = 0;

protected:
    int id_ = 0;
    std::string name_;
    std::map<int, int> counters_;
    std::vector<std::pair<int, bool>> damageReceivedThisTurn_; // (amount, isCombat)
    std::vector<int> attachedCardIds_;
};

} // namespace forge
