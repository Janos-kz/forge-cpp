#pragma once

#include "game/GameEnums.h"
#include "game/GameOutcome.h"
#include "game/Zone.h"
#include "game/ZoneType.h"
#include "game/Player.h"
#include "game/Card.h"
#include "game/MagicStack.h"
#include "game/trigger/TriggerHandler.h"
#include "game/replacement/ReplacementHandler.h"
#include "game/staticability/StaticAbility.h"
#include "game/action/GameAction.h"
#include "game/PhaseHandler.h"

#include <vector>
#include <memory>
#include <string>

namespace forge {

// Forward declarations
class MagicStack;
class PhaseHandler;
class TriggerHandler;
class ReplacementHandler;

// Game: the main game engine object
// Maps to forge.game.Game
class Game {
public:
    Game();
    ~Game() = default;

    // === Players ===
    void addPlayer(Player* player);
    Player* getPlayer(int index) const;
    Player* getPlayerById(int id) const;
    const std::vector<Player*>& getPlayers() const { return ingamePlayers_; }
    const std::vector<Player*>& getLostPlayers() const { return lostPlayers_; }
    int getNumPlayers() const { return static_cast<int>(ingamePlayers_.size()); }

    Player* getActivePlayer() const { return activePlayer_; }
    void setActivePlayer(Player* p) { activePlayer_ = p; }

    Player* getStartingPlayer() const { return startingPlayer_; }
    void setStartingPlayer(Player* p) { startingPlayer_ = p; }

    Player* getNextPlayerAfter(Player* player);
    std::vector<Player*> getPlayersInTurnOrder() const;

    // === Game flow ===
    GameStage getStage() const { return stage_; }
    void setStage(GameStage stage) { stage_ = stage; }
    bool isGameOver() const { return stage_ == GameStage::GameOver; }
    void setGameOver(GameEndReason reason);
    GameOutcome getOutcome() const { return outcome_; }

    // === Turn ===
    int getTurnNumber() const { return turnNumber_; }
    void nextTurn() { turnNumber_++; }
    void incrementPhase() { phaseNumber_++; }

    // === Timestamps ===
    long getNextTimestamp() { return ++timestamp_; }
    long getTimestamp() const { return timestamp_; }
    int getNextCardId() { return ++cardIdCounter_; }
    int getNextHiddenCardId() { return ++hiddenCardIdCounter_; }

    // === Stack Zone ===
    Zone* getStackZone() { return &stackZone_; }
    const Zone* getStackZone() const { return &stackZone_; }

    // === Magic Stack ===
    MagicStack& getStack() { return stack_; }
    const MagicStack& getStack() const { return stack_; }

    // === Trigger Handler ===
    TriggerHandler& getTriggerHandler() { return triggerHandler_; }
    const TriggerHandler& getTriggerHandler() const { return triggerHandler_; }

    // === Replacement Handler ===
    ReplacementHandler& getReplacementHandler() { return replacementHandler_; }
    const ReplacementHandler& getReplacementHandler() const { return replacementHandler_; }

    // === Static Ability Handler ===
    StaticAbilityHandler& getStaticAbilityHandler() { return staticAbilityHandler_; }
    const StaticAbilityHandler& getStaticAbilityHandler() const { return staticAbilityHandler_; }

    // === Game Action ===
    GameAction& getAction() { return action_; }
    const GameAction& getAction() const { return action_; }

    // === Phase Handler ===
    PhaseHandler& getPhaseHandler() { return *phaseHandler_; }
    const PhaseHandler& getPhaseHandler() const { return *phaseHandler_; }
    PhaseType getPhase() const;
    Player* getPriorityPlayer() const;

    // === Card lookup ===
    Card* getCardById(int id);
    const Card* getCardById(int id) const;

    // === Card ownership ===
    void addCard(std::unique_ptr<Card> card);

    // === State snapshots (LKI) ===
    void stashLastStateBattlefield();
    void stashLastStateGraveyard();
    const std::vector<Card*>& getLastStateBattlefield() const { return lastStateBattlefield_; }
    const std::vector<Card*>& getLastStateGraveyard() const { return lastStateGraveyard_; }

    // === Special roles ===
    Player* getMonarch() const { return monarch_; }
    void setMonarch(Player* p) { monarch_ = p; }
    Player* getInitiative() const { return initiative_; }
    void setInitiative(Player* p) { initiative_ = p; }

    // === Player lifecycle ===
    void onPlayerLost(Player* p);

    // === Display ===
    std::string toString() const;

private:
    // Players
    std::vector<Player*> allPlayers_;
    std::vector<Player*> ingamePlayers_;
    std::vector<Player*> lostPlayers_;

    // Active player / turn
    Player* activePlayer_ = nullptr;
    Player* startingPlayer_ = nullptr;
    int turnNumber_ = 0;
    int phaseNumber_ = 0;

    // Stage
    GameStage stage_ = GameStage::BeforeMulligan;
    GameOutcome outcome_;

    // Global stack zone (not player-owned)
    Zone stackZone_;

    // Magic stack
    MagicStack stack_;

    // Trigger handler
    TriggerHandler triggerHandler_;

    // Replacement handler
    ReplacementHandler replacementHandler_;

    // Static ability handler
    StaticAbilityHandler staticAbilityHandler_;

    // Game action
    GameAction action_;

    // Phase handler (constructed in constructor body to avoid circular init issues)
    std::unique_ptr<PhaseHandler> phaseHandler_;

    // Card ID counters
    int cardIdCounter_ = 0;
    int hiddenCardIdCounter_ = 0;

    // Timestamps
    long timestamp_ = 0;

    // Special roles
    Player* monarch_ = nullptr;
    Player* initiative_ = nullptr;

    // LKI snapshots
    std::vector<Card*> lastStateBattlefield_;
    std::vector<Card*> lastStateGraveyard_;

    // Cards in game for lookup
    std::vector<std::unique_ptr<Card>> allCards_;
};

} // namespace forge
