#include "game/PhaseHandler.h"
#include "game/Game.h"
#include "game/Player.h"
#include "game/PlayerController.h"
#include "game/Combat.h"
#include "game/action/GameAction.h"
#include "game/MagicStack.h"
#include "game/ManaPool.h"
#include "game/spellability/SpellAbility.h"
#include "game/spellability/SpellAbilityStackInstance.h"
#include "game/ZoneType.h"
#include "game/staticability/StaticAbility.h"

namespace forge {

PhaseHandler::PhaseHandler(Game* game)
    : game_(game) {}

// ============================================================================
// Phase navigation
// ============================================================================

PhaseType PhaseHandler::getNextPhase() const {
    if (phase_ == PhaseType::Cleanup) {
        return PhaseType::Untap; // wrap to next turn
    }
    return ::forge::getNextPhase(phase_);
}

void PhaseHandler::advanceToNextPhase() {
    PhaseType next = getNextPhase();

    // Check for extra turns at cleanup->untap boundary
    if (phase_ == PhaseType::Cleanup) {
        // Handle extra turns (LIFO)
        if (!extraTurns_.empty()) {
            auto& extra = extraTurns_.back();
            playerTurn_ = extra.player;
            extraTurns_.pop_back();
        } else {
            // Normal turn rotation
            playerTurn_ = game_->getNextPlayerAfter(playerTurn_);
        }
        turn_++;
    }

    phase_ = next;
}

void PhaseHandler::devAdvanceToPhase(PhaseType target) {
    while (phase_ != target) {
        advanceToNextPhase();
    }
}

// ============================================================================
// Extra turns
// ============================================================================

void PhaseHandler::addExtraTurn(Player* player, bool skipUntap) {
    extraTurns_.push_back({player, skipUntap});
}

// ============================================================================
// Turn setup
// ============================================================================

void PhaseHandler::setupFirstTurn(Player* goesFirst) {
    playerTurn_ = goesFirst;
    turn_ = 1;
    phase_ = PhaseType::Untap;
    loopState_ = LoopState::PhaseBegin;
    firstPriorityPlayer_ = nullptr;
    consecutivePasses_ = 0;
}

void PhaseHandler::nextTurn() {
    playerPreviousTurn_ = playerTurn_;
    advanceToNextPhase();
    // Reset per-turn counters
    upkeepsThisTurn_ = 0;
    mainsThisTurn_ = 0;
    combatsThisTurn_ = 0;
}

// ============================================================================
// Phase begin actions
// ============================================================================

void PhaseHandler::onPhaseBegin() {
    auto& action = game_->getAction();

    switch (phase_) {
        case PhaseType::Untap:
            if (playerTurn_) {
                auto* bf = playerTurn_->getBattlefield();
                if (bf) {
                    for (auto* card : bf->getCards()) {
                        card->setTapped(false);
                    }
                }
            }
            // Clean up "until your next turn" effects
            game_->getStaticAbilityHandler().cleanByDuration(EffectDuration::UntilYourNextTurn);
            break;

        case PhaseType::Upkeep:
            upkeepsThisTurn_++;
            action.checkStateEffects();
            break;

        case PhaseType::Draw:
            if (turn_ > 1 || game_->getNumPlayers() > 2) {
                action.drawCards(playerTurn_, 1);
            }
            break;

        case PhaseType::Main1:
            mainsThisTurn_++;
            action.checkStateEffects();
            break;

        case PhaseType::CombatBegin:
            combatsThisTurn_++;
            combat_ = new Combat(playerTurn_);
            action.checkStateEffects();
            break;

        case PhaseType::CombatDeclareAttackers: {
            if (combat_ && playerTurn_) {
                PlayerController* ctrl = playerTurn_->getController();
                if (ctrl) {
                    ctrl->declareAttackers(playerTurn_, combat_, game_);
                }
            }
            action.checkStateEffects();
            break;
        }

        case PhaseType::CombatDeclareBlockers: {
            if (combat_) {
                auto defendingPlayers = combat_->getDefendingPlayers();
                for (auto* defPlayer : defendingPlayers) {
                    if (defPlayer && defPlayer->getController()) {
                        defPlayer->getController()->declareBlockers(defPlayer, combat_, game_);
                    }
                }
            }
            action.checkStateEffects();
            break;
        }

        case PhaseType::CombatFirstStrikeDamage:
            if (combat_) {
                combat_->assignCombatDamage(true, action);
            }
            action.checkStateEffects();
            break;

        case PhaseType::CombatDamage:
            if (combat_) {
                combat_->assignCombatDamage(false, action);
            }
            action.checkStateEffects();
            break;

        case PhaseType::CombatEnd:
            if (combat_) {
                combat_->endCombat();
                delete combat_;
                combat_ = nullptr;
            }
            action.checkStateEffects();
            break;

        case PhaseType::Main2:
            mainsThisTurn_++;
            action.checkStateEffects();
            break;

        case PhaseType::EndOfTurn:
            // Clean up "until end of turn" and "until end of combat" effects
            game_->getStaticAbilityHandler().cleanByDuration(EffectDuration::UntilEndOfTurn);
            game_->getStaticAbilityHandler().cleanByDuration(EffectDuration::UntilEndOfCombat);
            game_->getStaticAbilityHandler().cleanByDuration(EffectDuration::ThisPhase);
            action.clearTempPTBoosts();
            action.checkStateEffects();
            break;

        case PhaseType::Cleanup:
            // Clear end-of-turn shields and temp keywords
            action.clearDamageShields();
            action.clearRegenShields();
            action.clearTempKeywords();

            // Discard to max hand size
            if (playerTurn_ && !playerTurn_->isUnlimitedHandSize()) {
                int excess = static_cast<int>(playerTurn_->getHand()->size()) - playerTurn_->getMaxHandSize();
                for (int i = 0; i < excess; i++) {
                    auto* hand = playerTurn_->getHand();
                    if (!hand || hand->isEmpty()) break;
                    action.moveToGraveyard(hand->top());
                }
            }
            if (playerTurn_) {
                playerTurn_->onCleanupPhase();
            }
            action.checkStateEffects();
            break;

        default:
            break;
    }
}

// ============================================================================
// Phase end actions
// ============================================================================

void PhaseHandler::onPhaseEnd() {
    // Empty mana pools at every phase/step boundary
    for (auto* player : game_->getPlayers()) {
        player->emptyManaPool();
    }
}

// ============================================================================
// Priority helpers
// ============================================================================

void PhaseHandler::advancePriority() {
    if (!priorityPlayer_) return;
    priorityPlayer_ = game_->getNextPlayerAfter(priorityPlayer_);
}

GameStepResult PhaseHandler::checkAllPassed() {
    int numPlayers = game_->getNumPlayers();
    if (consecutivePasses_ >= numPlayers) {
        // All players passed
        consecutivePasses_ = 0;
        auto& stack = game_->getStack();
        if (stack.isEmpty()) {
            loopState_ = LoopState::PhaseEnd;
        } else {
            loopState_ = LoopState::CheckStack;
        }
    }
    return GameStepResult::Continue;
}

void PhaseHandler::processSpellAbility(SpellAbility* sa, Player* player) {
    auto& action = game_->getAction();

    // 1. Timing check
    if (!sa->canCastTiming(player)) {
        // Illegal timing — treat as pass
        consecutivePasses_++;
        advancePriority();
        checkAllPassed();
        return;
    }

    // 2. Set activating player
    sa->setActivatingPlayer(player);

    // 3. X cost: ask controller for X value
    if (sa->getPayCosts().hasX()) {
        PlayerController* ctrl = player->getController();
        if (ctrl) {
            int maxMana = player->getManaPool().getTotalMana();
            int xValue = ctrl->chooseNumber(
                "Choose X for " + sa->toString(), 0, maxMana);
            sa->getPayCosts().setXPaid(xValue);
        }
    }

    // 4. Cost check
    if (!sa->getPayCosts().canPay(player, sa)) {
        // Can't afford — treat as pass
        consecutivePasses_++;
        advancePriority();
        checkAllPassed();
        return;
    }

    // 5. Targeting (if SA uses targeting)
    if (sa->usesTargeting()) {
        PlayerController* ctrl = player->getController();
        if (ctrl) {
            ctrl->chooseTargets(sa->getTargets(), sa);
        }
        // If targets required but none chosen, treat as pass
        if (sa->getTargets().hasTargets() == 0) {
            consecutivePasses_++;
            advancePriority();
            checkAllPassed();
            return;
        }
    }

    // 6. Pay cost (mana from pool, tap host, pay life, etc.)
    sa->getPayCosts().pay(player, sa);

    // 7. Move spell card from hand to stack zone
    if (sa->isSpell() && sa->getHostCard()) {
        Card* host = sa->getHostCard();
        if (host->getZone() && host->getZone()->getZoneType() == ZoneType::Hand) {
            action.moveToStack(host, sa);
        }
    }

    // 8. Clone SA and add to stack
    auto saClone = sa->clone();
    auto si = std::make_unique<SpellAbilityStackInstance>(std::move(saClone));
    game_->getStack().add(std::move(si));

    // 9. Reset consecutive passes (someone played something, priority resets)
    consecutivePasses_ = 0;

    // 10. Track spell cast
    game_->getStack().addSpellCastThisTurn(sa);

    // Stay in GivePriority for next player
    loopState_ = LoopState::GivePriority;
}

// ============================================================================
// Game Loop — step-by-step state machine (P7)
// ============================================================================

GameStepResult PhaseHandler::mainLoopStep() {
    if (game_->isGameOver()) {
        return GameStepResult::GameOver;
    }

    switch (loopState_) {
    case LoopState::PhaseBegin: {
        onPhaseBegin();
        if (game_->isGameOver()) return GameStepResult::GameOver;

        // Give priority to active player (APNAP)
        priorityPlayer_ = playerTurn_;
        firstPriorityPlayer_ = playerTurn_;
        consecutivePasses_ = 0;
        loopState_ = LoopState::GivePriority;

        return GameStepResult::PhaseChange;
    }

    case LoopState::GivePriority: {
        if (!priorityPlayer_) {
            // No valid player — auto-advance
            consecutivePasses_++;
            advancePriority();
            return checkAllPassed();
        }

        // Ask controller for action
        PlayerController* controller = priorityPlayer_->getController();
        if (!controller) {
            // No controller installed — auto-pass (backward compat for tests)
            consecutivePasses_++;
            advancePriority();
            return checkAllPassed();
        }

        auto choices = controller->chooseSpellAbilityToPlay(priorityPlayer_, game_);
        if (choices.empty()) {
            // Player passed priority
            consecutivePasses_++;
            advancePriority();
            return checkAllPassed();
        }

        // Player wants to play an ability — process one SA
        processSpellAbility(choices[0], priorityPlayer_);
        return GameStepResult::Continue;
    }

    case LoopState::CheckStack: {
        auto& stack = game_->getStack();
        if (stack.isEmpty()) {
            loopState_ = LoopState::PhaseEnd;
            return GameStepResult::Continue;
        }

        // Resolve ONE item from the top of the stack
        stack.resolveTop();

        if (game_->isGameOver()) return GameStepResult::GameOver;

        loopState_ = LoopState::PostResolution;
        return GameStepResult::Continue;
    }

    case LoopState::PostResolution: {
        // Check SBAs after resolution
        game_->getAction().checkStateEffects();
        if (game_->isGameOver()) return GameStepResult::GameOver;

        // Reset priority to active player (CR 117.3b)
        priorityPlayer_ = playerTurn_;
        firstPriorityPlayer_ = playerTurn_;
        consecutivePasses_ = 0;
        loopState_ = LoopState::GivePriority;

        return GameStepResult::Continue;
    }

    case LoopState::PhaseEnd: {
        onPhaseEnd();
        if (game_->isGameOver()) return GameStepResult::GameOver;

        // Advance to next phase
        advanceToNextPhase();

        // Update game's active player tracking
        game_->setActivePlayer(playerTurn_);
        game_->nextTurn();

        loopState_ = LoopState::PhaseBegin;

        return GameStepResult::PhaseChange;
    }

    case LoopState::WaitingForInput:
        return GameStepResult::WaitingForInput;
    }

    return GameStepResult::Continue;
}

void PhaseHandler::mainGameLoop() {
    int maxSteps = 10000;
    while (!game_->isGameOver() && --maxSteps > 0) {
        auto result = mainLoopStep();
        if (result == GameStepResult::GameOver) break;
        if (result == GameStepResult::WaitingForInput) break;
    }
}

// ============================================================================
// Display
// ============================================================================

std::string PhaseHandler::toString() const {
    std::string result = "Turn " + std::to_string(turn_);
    if (playerTurn_) {
        result += " (" + playerTurn_->getName() + ")";
    }
    result += " - " + getPhaseString();
    return result;
}

} // namespace forge
