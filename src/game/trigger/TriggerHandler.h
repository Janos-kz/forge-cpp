#pragma once

#include "game/trigger/TriggerType.h"
#include "game/trigger/Trigger.h"
#include "game/trigger/TriggerWaiting.h"
#include "game/ability/AbilityKey.h"

#include <vector>
#include <list>
#include <memory>
#include <set>
#include <functional>

namespace forge {

// Forward declarations
class Game;
class Card;
class Player;
class SpellAbility;
class MagicStack;

// TriggerHandler: central orchestrator for the trigger system
// Maps to forge.game.trigger.TriggerHandler
//
// Responsibilities:
// - Register/unregister triggers from cards
// - Fire triggers when game events occur
// - Handle delayed triggers (created by DelayedTrigger effect)
// - Manage trigger suppression
// - Defer trigger processing when stack is frozen
class TriggerHandler {
public:
    explicit TriggerHandler(Game* game);
    ~TriggerHandler() = default;

    // === Registration ===

    // Rebuild the active trigger list from all cards in the game
    void resetActiveTriggers();

    // Register triggers from a specific card
    void registerActiveTrigger(Card* card, bool onlyExtrinsic = false);

    // Register a trigger that looks back in time (e.g., dies triggers)
    void registerActiveLTBTrigger(Card* card);

    // === Delayed triggers ===

    void registerDelayedTrigger(std::unique_ptr<Trigger> trigger);
    void registerThisTurnDelayedTrigger(std::unique_ptr<Trigger> trigger);
    void clearThisTurnDelayedTriggers();
    void handlePlayerDefinedDelayedTriggers(Player* player);

    // === Suppression ===

    void suppressMode(TriggerType mode);
    void clearSuppression(TriggerType mode);
    bool isSuppressed(TriggerType mode) const;
    void setSuppressAll(bool suppress);
    bool isSuppressAll() const { return suppressAll_; }

    // === Firing ===

    // Fire triggers for the given event type
    void runTrigger(TriggerType mode, RunParams runParams, bool holdTrigger = false);

    // Process all deferred triggers (called when stack unfreezes)
    void runWaitingTriggers();

    // === Active triggers ===

    const std::vector<std::unique_ptr<Trigger>>& getActiveTriggers() const { return activeTriggers_; }
    const std::vector<std::unique_ptr<Trigger>>& getDelayedTriggers() const { return delayedTriggers_; }

    // === Turn lifecycle ===

    void onNextTurn();
    void clearActiveTriggers();

    // === Trigger ID management ===

    static int getNextTriggerId();

    // === Debug ===

    std::string toString() const;

private:
    // Check if a trigger is eligible to be in activeTriggers
    bool isTriggerActive(const Trigger* trigger) const;

    // Full eligibility check for firing
    bool canRunTrigger(const Trigger* trigger, TriggerType mode, const RunParams& runParams) const;

    // Process a single trigger event
    bool runWaitingTrigger(const TriggerWaiting& wt);

    // Execute a single trigger
    void runSingleTrigger(Trigger* trigger, const RunParams& runParams, Player* controller);

    // Remove a delayed trigger after it fires
    void removeDelayedTrigger(const Trigger* trigger);

    Game* game_;
    std::vector<std::unique_ptr<Trigger>> activeTriggers_;
    std::vector<std::unique_ptr<Trigger>> delayedTriggers_;
    std::vector<std::unique_ptr<Trigger>> thisTurnDelayedTriggers_;
    std::list<TriggerWaiting> waitingTriggers_;
    std::set<TriggerType> suppressedModes_;
    bool suppressAll_ = false;
};

} // namespace forge
