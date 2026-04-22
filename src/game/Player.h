#pragma once

#include "game/GameEntity.h"
#include "game/Zone.h"
#include "core/Deck.h"
#include "game/ManaPool.h"

#include <string>
#include <vector>
#include <map>
#include <memory>

namespace forge {

// Forward declarations
class Game;
class Card;
class PlayerController;

// Player loss reasons
// Maps to forge.game.player.GameLossReason
enum class GameLossReason {
    Conceded,
    LifeReachedZero,
    Milled,
    Poisoned,
    SpellEffect,
    CommanderDamage,
    OpponentWon,
    IntentionalDraw
};

// Player: in-game player entity
// Maps to forge.game.player.Player
class Player : public GameEntity {
public:
    Player(const std::string& name, Game* game, int id);
    ~Player() override = default;

    // GameEntity interface
    Game* getGame() override { return game_; }
    GameEntityView* getView() override; // placeholder
    int addDamageAfterPrevention(int amount, int sourceCardId, bool isCombat) override;

    // === Life ===
    int getLife() const { return life_; }
    bool setLife(int newLife);
    bool gainLife(int amount);
    bool loseLife(int amount);
    bool payLife(int amount);
    bool canPayLife(int amount) const { return life_ >= amount; }
    int getStartingLife() const { return startingLife_; }
    void setStartingLife(int life) { startingLife_ = life; }

    // Per-turn life tracking
    int getLifeLostThisTurn() const { return lifeLostThisTurn_; }
    int getLifeGainedThisTurn() const { return lifeGainedThisTurn_; }
    void resetLifeTracking() { lifeLostThisTurn_ = 0; lifeGainedThisTurn_ = 0; }

    // === Poison ===
    int getPoisonCounters() const { return poisonCounters_; }
    void addPoisonCounters(int amount);
    void removePoisonCounters(int amount);

    // === Hand ===
    int getMaxHandSize() const { return maxHandSize_; }
    void setMaxHandSize(int size) { maxHandSize_ = size; }
    bool isUnlimitedHandSize() const { return unlimitedHandSize_; }
    void setUnlimitedHandSize(bool v) { unlimitedHandSize_ = v; }

    int getNumDrawnThisTurn() const { return numDrawnThisTurn_; }
    void addDrawnThisTurn() { numDrawnThisTurn_++; }

    // === Lands ===
    int getLandsPlayedThisTurn() const { return landsPlayedThisTurn_; }
    void addLandPlayed() { landsPlayedThisTurn_++; }

    // === Spells ===
    int getSpellsCastThisTurn() const { return spellsCastThisTurn_; }
    void addSpellCast() { spellsCastThisTurn_++; }
    int getSpellsCastThisGame() const { return spellsCastThisGame_; }

    // === Commander ===
    const std::vector<Card*>& getCommanders() const { return commanders_; }
    void addCommander(Card* c);
    void removeCommander(Card* c);
    bool isCommander(Card* c) const;

    int getCommanderDamage(Card* commander) const;
    void addCommanderDamage(Card* commander, int damage);
    bool hasTakenCommanderDamageFrom(Card* commander) const;

    // === Monarch / Initiative ===
    bool isMonarch() const { return monarch_; }
    void setMonarch(bool v) { monarch_ = v; }
    bool hasInitiative() const { return initiative_; }
    void setInitiative(bool v) { initiative_ = v; }

    // === Win/Loss ===
    bool hasLost() const { return lost_; }
    bool hasWon() const { return won_; }
    bool isInGame() const { return !lost_ && !won_; }
    void lose(GameLossReason reason);
    void concede();
    void altWin();
    bool cantLose() const { return cantLose_; }
    void setCantLose(bool v) { cantLose_ = v; }
    bool cantWin() const { return cantWin_; }
    void setCantWin(bool v) { cantWin_ = v; }

    // === Zones ===
    PlayerZone* getZone(ZoneType zt);
    const PlayerZone* getZone(ZoneType zt) const;
    std::vector<Card*> getCardsIn(ZoneType zt) const;

    // === Convenience zone accessors ===
    PlayerZone* getLibrary() const;
    PlayerZone* getHand() const;
    PlayerZone* getGraveyard() const;
    PlayerZone* getBattlefield() const;
    PlayerZone* getExile() const;
    PlayerZone* getCommand() const;

    // === Teams ===
    int getTeam() const { return teamNumber_; }
    void setTeam(int team) { teamNumber_ = team; }

    // === Controller ===
    PlayerController* getController() const { return controller_; }
    void setController(PlayerController* ctrl) { controller_ = ctrl; }

    // === Per-turn cleanup ===
    void onCleanupPhase();

    // === Mana ===
    ManaPool& getManaPool() { return manaPool_; }
    const ManaPool& getManaPool() const { return manaPool_; }
    void emptyManaPool() { manaPool_.clearPool(); }

    // === Display ===
    std::string toString() const;

private:
    Game* game_;
    PlayerController* controller_ = nullptr;

    // Life
    int life_ = 20;
    int startingLife_ = 20;
    int lifeLostThisTurn_ = 0;
    int lifeGainedThisTurn_ = 0;

    // Poison
    int poisonCounters_ = 0;

    // Hand
    int maxHandSize_ = 7;
    bool unlimitedHandSize_ = false;
    int numDrawnThisTurn_ = 0;

    // Lands
    int landsPlayedThisTurn_ = 0;

    // Spells
    int spellsCastThisTurn_ = 0;
    int spellsCastThisGame_ = 0;

    // Commander
    std::vector<Card*> commanders_;
    std::map<int, int> commanderDamage_; // card ID -> damage

    // Status
    bool monarch_ = false;
    bool initiative_ = false;
    bool lost_ = false;
    bool won_ = false;
    bool cantLose_ = false;
    bool cantWin_ = false;
    GameLossReason lossReason_ = GameLossReason::Conceded;

    // Teams
    int teamNumber_ = -1; // -1 = FFA

    // Zones
    std::map<ZoneType, std::unique_ptr<PlayerZone>> zones_;

    // Mana pool
    ManaPool manaPool_;
};

} // namespace forge
