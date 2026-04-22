#include "game/trigger/TriggerHandler.h"
#include "game/Game.h"
#include "game/Card.h"
#include "game/Player.h"
#include "game/MagicStack.h"

namespace forge {

TriggerHandler::TriggerHandler(Game* game)
    : game_(game) {}

// ============================================================
// Registration
// ============================================================

void TriggerHandler::resetActiveTriggers() {
    activeTriggers_.clear();
    if (!game_) return;

    // Iterate all cards in game and register their triggers
    // Future: game->forEachCardInGame(...)
    // For now, activeTriggers are populated via registerActiveTrigger()
}

void TriggerHandler::registerActiveTrigger(Card* card, bool onlyExtrinsic) {
    if (!card) return;

    // Future: iterate card's triggers and add eligible ones
    // When card triggers are stored on Card objects:
    //   for (auto& trigger : card->getTriggers()) {
    //       if (onlyExtrinsic && trigger->isIntrinsic()) continue;
    //       if (isTriggerActive(trigger.get())) {
    //           activeTriggers_.push_back(std::move(trigger));
    //       }
    //   }
    (void)onlyExtrinsic;
}

void TriggerHandler::registerActiveLTBTrigger(Card* card) {
    if (!card) return;

    // Future: register only triggers that look back in time
    // for (auto& trigger : card->getTriggers()) {
    //     if (trigger->looksBackInTime() && isTriggerActive(trigger.get())) {
    //         activeTriggers_.push_back(std::move(trigger));
    //     }
    // }
}

// ============================================================
// Delayed triggers
// ============================================================

void TriggerHandler::registerDelayedTrigger(std::unique_ptr<Trigger> trigger) {
    if (trigger) {
        delayedTriggers_.push_back(std::move(trigger));
    }
}

void TriggerHandler::registerThisTurnDelayedTrigger(std::unique_ptr<Trigger> trigger) {
    if (trigger) {
        // Note: we can't clone abstract Trigger; move it to delayed and track separately
        delayedTriggers_.push_back(std::move(trigger));
    }
}

void TriggerHandler::clearThisTurnDelayedTriggers() {
    thisTurnDelayedTriggers_.clear();
}

void TriggerHandler::handlePlayerDefinedDelayedTriggers(Player* player) {
    // Future: move player-specific delayed triggers into active list
    (void)player;
}

// ============================================================
// Suppression
// ============================================================

void TriggerHandler::suppressMode(TriggerType mode) {
    suppressedModes_.insert(mode);
}

void TriggerHandler::clearSuppression(TriggerType mode) {
    suppressedModes_.erase(mode);
}

bool TriggerHandler::isSuppressed(TriggerType mode) const {
    return suppressAll_ || suppressedModes_.count(mode) > 0;
}

void TriggerHandler::setSuppressAll(bool suppress) {
    suppressAll_ = suppress;
}

// ============================================================
// Firing
// ============================================================

void TriggerHandler::runTrigger(TriggerType mode, RunParams runParams, bool holdTrigger) {
    if (isSuppressed(mode)) return;

    // Always triggers run immediately
    if (mode == TriggerType::Always) {
        TriggerWaiting wt;
        wt.mode = mode;
        wt.params = std::move(runParams);
        runWaitingTrigger(wt);
        return;
    }

    // If stack is frozen or holding, defer
    if (holdTrigger) {
        TriggerWaiting wt;
        wt.mode = mode;
        wt.params = std::move(runParams);
        waitingTriggers_.push_back(std::move(wt));
        return;
    }

    // Process immediately
    TriggerWaiting wt;
    wt.mode = mode;
    wt.params = std::move(runParams);
    runWaitingTrigger(wt);
}

void TriggerHandler::runWaitingTriggers() {
    while (!waitingTriggers_.empty()) {
        auto wt = std::move(waitingTriggers_.front());
        waitingTriggers_.pop_front();
        runWaitingTrigger(wt);
    }
}

bool TriggerHandler::isTriggerActive(const Trigger* trigger) const {
    if (!trigger) return false;

    // Check suppression
    if (isSuppressed(trigger->getMode())) return false;

    // Check activation limits
    if (!trigger->checkActivationLimit()) return false;

    // Phase check
    if (!trigger->phasesCheck(game_)) return false;

    return true;
}

bool TriggerHandler::canRunTrigger(const Trigger* trigger, TriggerType mode, const RunParams& runParams) const {
    if (!trigger) return false;

    // Mode must match
    if (trigger->getMode() != mode) return false;

    // Check suppression
    if (isSuppressed(mode)) return false;

    // Check activation limits
    if (!trigger->checkActivationLimit()) return false;

    // Check requirements
    if (!trigger->requirementsCheck(game_)) return false;

    // Check phase restrictions
    if (!trigger->phasesCheck(game_)) return false;

    // Check zone restrictions
    // Future: get host card zone and call trigger->zonesCheck()

    // Perform test (subclass-specific matching)
    if (!trigger->performTest(runParams)) return false;

    return true;
}

bool TriggerHandler::runWaitingTrigger(const TriggerWaiting& wt) {
    bool anyFired = false;

    // Check active triggers
    for (auto& trigger : activeTriggers_) {
        if (canRunTrigger(trigger.get(), wt.mode, wt.params)) {
            // Determine controller (host card's controller)
            Player* controller = nullptr;
            if (auto* hostCard = trigger->getHostCard()) {
                controller = hostCard->getController();
            }
            runSingleTrigger(trigger.get(), wt.params, controller);
            anyFired = true;
        }
    }

    // Check delayed triggers (remove matching ones)
    for (auto it = delayedTriggers_.begin(); it != delayedTriggers_.end(); ) {
        if (canRunTrigger(it->get(), wt.mode, wt.params)) {
            Player* controller = nullptr;
            if (auto* hostCard = (*it)->getHostCard()) {
                controller = hostCard->getController();
            }
            runSingleTrigger(it->get(), wt.params, controller);
            anyFired = true;
            it = delayedTriggers_.erase(it);
        } else {
            ++it;
        }
    }

    return anyFired;
}

void TriggerHandler::runSingleTrigger(Trigger* trigger, const RunParams& runParams, Player* controller) {
    if (!trigger || !game_) return;

    // Get or create the overriding ability
    SpellAbility* sa = trigger->getOverridingAbility();
    if (!sa) return;

    // Set triggering objects
    trigger->setTriggeringObjects(sa, runParams);

    // Record activation
    trigger->recordActivation();

    if (trigger->isStatic()) {
        // Static triggers fire immediately without going on the stack
        // Future: resolve immediately
    } else {
        // Add to stack
        // Note: the triggering spell ability should be cloned from the overriding ability
        // For now, we just push a simple stack instance
        // Future: proper ability cloning
    }

    (void)controller;
}

void TriggerHandler::removeDelayedTrigger(const Trigger* trigger) {
    for (auto it = delayedTriggers_.begin(); it != delayedTriggers_.end(); ++it) {
        if (it->get() == trigger) {
            delayedTriggers_.erase(it);
            return;
        }
    }
}

// ============================================================
// Turn lifecycle
// ============================================================

void TriggerHandler::onNextTurn() {
    // Clear per-turn activation counters
    for (auto& trigger : activeTriggers_) {
        trigger->resetTurnActivations();
    }
    for (auto& trigger : delayedTriggers_) {
        trigger->resetTurnActivations();
    }

    // Clear this-turn delayed triggers
    clearThisTurnDelayedTriggers();
}

void TriggerHandler::clearActiveTriggers() {
    activeTriggers_.clear();
}

// ============================================================
// Trigger ID management
// ============================================================

int TriggerHandler::getNextTriggerId() {
    static int nextId = 1;
    return nextId++;
}

// ============================================================
// Debug
// ============================================================

std::string TriggerHandler::toString() const {
    std::string result = "TriggerHandler:";
    result += "\n  Active: " + std::to_string(activeTriggers_.size());
    result += "\n  Delayed: " + std::to_string(delayedTriggers_.size());
    result += "\n  Waiting: " + std::to_string(waitingTriggers_.size());
    result += "\n  Suppressed: " + std::to_string(suppressedModes_.size());
    return result;
}

} // namespace forge
