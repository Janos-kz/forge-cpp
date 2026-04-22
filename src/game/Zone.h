#pragma once

#include "game/ZoneType.h"
#include <vector>
#include <string>
#include <functional>
#include <algorithm>
#include <random>

namespace forge {

// Forward declarations
class Card;
class Player;
class Game;

// Zone: base class for all card zones
// Maps to forge.game.zone.Zone
class Zone {
public:
    Zone(ZoneType type, Game* game);
    virtual ~Zone() = default;

    // Type
    ZoneType getZoneType() const { return zoneType_; }
    bool is(ZoneType zt) const { return zoneType_ == zt; }
    std::string toString() const { return zoneToString(zoneType_); }

    // Game reference
    Game* getGame() const { return game_; }

    // Player (null for stack)
    virtual Player* getPlayer() const { return nullptr; }

    // Card management
    virtual void add(Card* card);
    virtual void add(Card* card, int index);
    void remove(Card* card);
    bool contains(Card* card) const;
    Card* get(int index) const;

    // Size
    int size() const { return static_cast<int>(cards_.size()); }
    bool isEmpty() const { return cards_.empty(); }

    // Access
    const std::vector<Card*>& getCards() const { return cards_; }
    Card* top() const { return cards_.empty() ? nullptr : cards_.back(); }
    Card* bottom() const { return cards_.empty() ? nullptr : cards_.front(); }

    // Reorder
    void reorder(Card* card, int index);

    // Shuffle
    void shuffle();

    // Turn tracking
    void resetCardsAddedThisTurn();

    // Comparison
    bool operator==(const Zone& other) const { return zoneType_ == other.zoneType_; }

protected:
    std::vector<Card*> cards_;
    ZoneType zoneType_;
    Game* game_;
};

// PlayerZone: zone owned by a player
// Maps to forge.game.zone.PlayerZone
class PlayerZone : public Zone {
public:
    PlayerZone(ZoneType type, Player* player, Game* game);
    ~PlayerZone() override = default;

    Player* getPlayer() const override { return player_; }

    // Battlefield-specific: phased-out filtering
    virtual bool isBattlefield() const { return false; }

    // Summoning sickness (for battlefield)
    virtual void add(Card* card) override;
    virtual void add(Card* card, int index) override;

protected:
    Player* player_;
    bool trigger_ = true; // summoning sickness on add
};

// BattlefieldZone: specialized player zone for battlefield
// Maps to forge.game.zone.PlayerZoneBattlefield
class BattlefieldZone : public PlayerZone {
public:
    BattlefieldZone(Player* player, Game* game);
    ~BattlefieldZone() override = default;

    bool isBattlefield() const override { return true; }

    // Get cards (optionally excluding phased-out)
    std::vector<Card*> getCards(bool excludePhasedOut) const;

    void setTriggerSickness(bool v) { trigger_ = v; }

    // Melded cards
    void addToMelded(Card* card);
    void removeFromMelded(Card* card);
    const std::vector<Card*>& getMeldedCards() const { return meldedCards_; }

    void add(Card* card) override;
    void add(Card* card, int index) override;

private:
    std::vector<Card*> meldedCards_;
};

} // namespace forge
