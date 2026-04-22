#pragma once

#include "game/PhaseType.h"
#include "game/GameStepResult.h"
#include <vector>
#include <functional>

namespace forge {

// Forward declarations
class Game;
class Player;
class Combat;
class SpellAbility;

// Extra turn info (for extra turn effects)
struct ExtraTurn {
    Player* player = nullptr;
    bool skipUntap = false;
};

// Internal state machine states for the game loop
enum class LoopState {
    PhaseBegin,       // execute onPhaseBegin()
    GivePriority,     // ask current priority player for input
    CheckStack,       // if stack non-empty resolve top, if empty end phase
    PostResolution,  // check SBAs, collect triggered abilities
    PhaseEnd,         // mana cleanup, advance phase
    WaitingForInput   // waiting for player controller callback
};

// PhaseHandler: manages the turn structure and phase transitions
// Maps to forge.game.phase.PhaseHandler
class PhaseHandler {
public:
    explicit PhaseHandler(Game* game);
    ~PhaseHandler() = default;

    // Phase access
    PhaseType getPhase() const { return phase_; }
    bool hasPhase() const { return phase_ != PhaseType::Untap || turn_ > 0; }
    std::string getPhaseString() const { return phaseToString(phase_); }

    bool is(PhaseType p) const { return phase_ == p; }
    bool isMain() const { return isMainPhase(phase_); }
    bool isCombat() const { return isCombatPhase(phase_); }

    // Turn
    int getTurn() const { return turn_; }
    Player* getPlayerTurn() const { return playerTurn_; }
    void setPlayerTurn(Player* p) { playerTurn_ = p; }
    Player* getPreviousPlayerTurn() const { return playerPreviousTurn_; }

    // Priority
    Player* getPriorityPlayer() const { return priorityPlayer_; }
    void setPriorityPlayer(Player* p) { priorityPlayer_ = p; }

    // Combat
    Combat* getCombat() const { return combat_; }
    bool inCombat() const { return combat_ != nullptr; }

    // Phase navigation
    void devAdvanceToPhase(PhaseType target);
    void advanceToNextPhase();
    PhaseType getNextPhase() const;

    // Extra turns
    void addExtraTurn(Player* player, bool skipUntap);
    bool hasExtraTurns() const { return !extraTurns_.empty(); }

    // Turn management
    void setupFirstTurn(Player* goesFirst);
    void nextTurn();

    // Phase begin/end actions
    void onPhaseBegin();
    void onPhaseEnd();

    // Game loop
    void mainGameLoop();
    GameStepResult mainLoopStep();

    std::string toString() const;

private:
    // Priority helpers
    void advancePriority();
    GameStepResult checkAllPassed();
    void processSpellAbility(SpellAbility* sa, Player* player);

    Game* game_;
    PhaseType phase_ = PhaseType::Untap;
    int turn_ = 0;

    Player* playerTurn_ = nullptr;
    Player* playerPreviousTurn_ = nullptr;
    Player* priorityPlayer_ = nullptr;

    Combat* combat_ = nullptr;

    // Extra turn stack (LIFO)
    std::vector<ExtraTurn> extraTurns_;

    // Phase-specific tracking
    int upkeepsThisTurn_ = 0;
    int mainsThisTurn_ = 0;
    int combatsThisTurn_ = 0;

    // State machine
    LoopState loopState_ = LoopState::PhaseBegin;
    Player* firstPriorityPlayer_ = nullptr;
    int consecutivePasses_ = 0;
};

} // namespace forge
