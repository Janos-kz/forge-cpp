#include "game/action/GameAction.h"
#include "game/Game.h"
#include "game/Card.h"
#include "game/Player.h"
#include "game/PlayerController.h"
#include "game/Zone.h"
#include "game/ZoneType.h"
#include "game/Combat.h"
#include "game/ability/AbilityKey.h"
#include "game/ability/EffectRegistry.h"
#include "game/trigger/TriggerType.h"
#include "game/CounterType.h"

#include <algorithm>
#include <random>

namespace forge {

GameAction::GameAction(Game* game)
    : game_(game) {}

// ============================================================================
// Zone transitions
// ============================================================================

Zone* GameAction::getDestinationZone(ZoneType destination, Card* card) {
    if (destination == ZoneType::Stack) {
        return game_->getStackZone();
    }
    // Player-owned zones
    if (card && card->getOwner()) {
        return card->getOwner()->getZone(destination);
    }
    return nullptr;
}

void GameAction::updateCardStateOnZoneChange(Card* card, ZoneType origin, ZoneType destination) {
    if (!card) return;

    // Leaving battlefield cleanup
    if (origin == ZoneType::Battlefield) {
        card->clearDamage();
    }

    // Entering battlefield
    if (destination == ZoneType::Battlefield) {
        card->setSickness(true);
    }

    // Entering hand
    if (destination == ZoneType::Hand) {
        card->setSickness(false);
    }

    // Update zone pointer
    card->setTurnInZone(game_->getTurnNumber());
    card->setGameTimestamp(game_->getNextTimestamp());
}

void GameAction::moveTo(ZoneType destination, Card* card, SpellAbility* sa) {
    if (!card) return;

    ZoneType origin = ZoneType::None;
    Zone* originZone = card->getZone();
    if (originZone) {
        origin = originZone->getZoneType();
    }

    // Run replacement effects (ReplacementType::Move)
    RunParams params;
    params[AbilityKey::Card] = card;
    params[AbilityKey::Destination] = static_cast<int>(destination);
    if (origin != ZoneType::None) {
        params[AbilityKey::Origin] = static_cast<int>(origin);
    }
    if (sa) params[AbilityKey::SpellAbility] = sa;

    auto result = game_->getReplacementHandler().run(ReplacementType::Move, std::move(params));
    if (result == ReplacementResult::Replaced) {
        return; // Replacement handled the move
    }

    // Remove from origin
    if (originZone) {
        originZone->remove(card);
    }

    // Determine destination and add
    Zone* destZone = getDestinationZone(destination, card);
    if (destZone) {
        card->setZone(destZone);
        destZone->add(card);
    }

    // Update card state
    updateCardStateOnZoneChange(card, origin, destination);

    // Fire ChangesZone trigger
    RunParams triggerParams;
    triggerParams[AbilityKey::Card] = card;
    if (origin != ZoneType::None) {
        triggerParams[AbilityKey::Origin] = static_cast<int>(origin);
    }
    triggerParams[AbilityKey::Destination] = static_cast<int>(destination);
    if (sa) triggerParams[AbilityKey::SpellAbility] = sa;
    game_->getTriggerHandler().runTrigger(TriggerType::ChangesZone, std::move(triggerParams));
}

void GameAction::moveToGraveyard(Card* card, SpellAbility* sa) {
    moveTo(ZoneType::Graveyard, card, sa);
}

void GameAction::moveToHand(Card* card, SpellAbility* sa) {
    moveTo(ZoneType::Hand, card, sa);
}

void GameAction::moveToPlay(Card* card, SpellAbility* sa) {
    moveTo(ZoneType::Battlefield, card, sa);
}

void GameAction::moveToLibrary(Card* card, SpellAbility* sa, int libraryPosition) {
    (void)libraryPosition; // Future: use for position within library
    moveTo(ZoneType::Library, card, sa);
}

void GameAction::moveToStack(Card* card, SpellAbility* sa) {
    moveTo(ZoneType::Stack, card, sa);
}

void GameAction::exile(Card* card, SpellAbility* sa) {
    moveTo(ZoneType::Exile, card, sa);

    // Fire Exiled trigger (Forge fires this in addition to ChangesZone)
    if (card) {
        RunParams params;
        params[AbilityKey::Card] = card;
        if (sa) params[AbilityKey::SpellAbility] = sa;
        game_->getTriggerHandler().runTrigger(TriggerType::Exiled, std::move(params));
    }
}

void GameAction::ceaseToExist(Card* card) {
    if (!card) return;
    Zone* zone = card->getZone();
    if (zone) {
        zone->remove(card);
    }
    card->setZone(nullptr);
}

void GameAction::sacrifice(Card* card, SpellAbility* sa) {
    if (!card || !card->isInPlay()) return;

    // Fire Sacrificed trigger
    RunParams params;
    params[AbilityKey::Card] = card;
    if (sa) params[AbilityKey::SpellAbility] = sa;
    game_->getTriggerHandler().runTrigger(TriggerType::Sacrificed, std::move(params));

    moveToGraveyard(card, sa);
}

void GameAction::destroy(Card* card, SpellAbility* sa) {
    if (!card || !card->isInPlay()) return;
    if (hasIndestructible(card)) return;

    // Check regeneration shield
    if (hasRegenShield(card)) {
        consumeRegenShield(card);
        card->setTapped(true);
        card->clearDamage();

        // Remove from combat if applicable
        auto* combat = game_->getPhaseHandler().getCombat();
        if (combat) {
            if (combat->isAttacking(card)) {
                combat->removeAttacker(card);
            }
            if (combat->isBlocking(card)) {
                combat->removeBlockerFromAll(card);
            }
        }
        return;
    }

    // Fire Destroyed trigger
    RunParams params;
    params[AbilityKey::Card] = card;
    if (sa) params[AbilityKey::SpellAbility] = sa;
    game_->getTriggerHandler().runTrigger(TriggerType::Destroyed, std::move(params));

    moveToGraveyard(card, sa);
}

// ============================================================================
// State-based actions (CR 704)
// ============================================================================

bool GameAction::checkStateEffects() {
    bool stateChanged = true;
    int maxIterations = 10;

    while (stateChanged && maxIterations-- > 0) {
        stateChanged = false;

        // CR 704.5a: A player with 0 or less life loses
        for (auto* player : game_->getPlayers()) {
            if (player->getLife() <= 0 && !player->cantLose() && player->isInGame()) {
                player->lose(GameLossReason::LifeReachedZero);
                game_->onPlayerLost(player);
                stateChanged = true;
            }
        }

        // CR 704.5b: A player with 10+ poison counters loses
        for (auto* player : game_->getPlayers()) {
            if (player->getPoisonCounters() >= 10 && !player->cantLose() && player->isInGame()) {
                player->lose(GameLossReason::Poisoned);
                game_->onPlayerLost(player);
                stateChanged = true;
            }
        }

        // CR 704.5d: Token in non-battlefield zone ceases to exist
        for (auto* player : game_->getPlayers()) {
            for (ZoneType zt : {ZoneType::Hand, ZoneType::Graveyard, ZoneType::Library, ZoneType::Exile}) {
                auto* zone = player->getZone(zt);
                if (!zone) continue;
                auto cards = zone->getCards();
                for (auto* card : cards) {
                    if (card->isToken()) {
                        ceaseToExist(card);
                        stateChanged = true;
                    }
                }
            }
        }

        // CR 704.5f: Creature with toughness <= 0 is destroyed
        for (auto* player : game_->getPlayers()) {
            auto* bf = player->getBattlefield();
            if (!bf) continue;
            auto cards = bf->getCards();
            for (auto* card : cards) {
                if (card->getCurrentState().getType().isCreature() &&
                    card->getNetToughness() <= 0 &&
                    !card->isPhasedOut()) {
                    destroy(card); // uses destroy() so regen shields and indestructible apply
                    if (!card->isInPlay()) stateChanged = true;
                }
            }
        }

        // CR 704.5g: Creature with lethal damage is destroyed
        for (auto* player : game_->getPlayers()) {
            auto* bf = player->getBattlefield();
            if (!bf) continue;
            auto cards = bf->getCards();
            for (auto* card : cards) {
                if (card->getCurrentState().getType().isCreature() &&
                    card->getDamage() >= card->getLethalDamage() &&
                    !card->isPhasedOut()) {
                    destroy(card); // uses destroy() so regen shields and indestructible apply
                    if (!card->isInPlay()) stateChanged = true;
                }
            }
        }

        // Planeswalker loyalty = 0
        for (auto* player : game_->getPlayers()) {
            auto* bf = player->getBattlefield();
            if (!bf) continue;
            auto cards = bf->getCards();
            for (auto* card : cards) {
                if (card->getCurrentState().getType().isPlaneswalker() &&
                    card->getLoyalty() <= 0 &&
                    !card->isPhasedOut()) {
                    moveToGraveyard(card);
                    stateChanged = true;
                }
            }
        }

        // CR 704.5q: +1/+1 and -1/-1 counter annihilation
        for (auto* player : game_->getPlayers()) {
            auto* bf = player->getBattlefield();
            if (!bf) continue;
            auto cards = bf->getCards();
            for (auto* card : cards) {
                int p1p1 = card->getCounter(1);  // P1P1 counter type
                int m1m1 = card->getCounter(2);  // M1M1 counter type
                if (p1p1 > 0 && m1m1 > 0) {
                    int remove = std::min(p1p1, m1m1);
                    card->subtractCounter(1, remove);
                    card->subtractCounter(2, remove);
                    if (remove > 0) stateChanged = true;
                }
            }
        }

        // Check game over
        if (checkGameOverCondition()) {
            return true;
        }
    }

    return stateChanged;
}

void GameAction::checkStaticAbilities() {
    // Rebuild and apply static abilities
    // Future: iterate all cards in play and their static abilities
    auto& sah = game_->getStaticAbilityHandler();

    for (auto* player : game_->getPlayers()) {
        auto* bf = player->getBattlefield();
        if (!bf) continue;
        for (auto* card : bf->getCards()) {
            sah.applyToCard(card);
        }
    }
}

bool GameAction::checkGameOverCondition() {
    if (game_->getNumPlayers() <= 1) {
        game_->setGameOver(GameEndReason::AllOpponentsLost);
        return true;
    }

    for (auto* player : game_->getPlayers()) {
        if (player->hasWon()) {
            game_->setGameOver(GameEndReason::WinsGameSpellEffect);
            return true;
        }
    }

    return false;
}

bool GameAction::canBeDestroyed(Card* card) const {
    return card && !hasIndestructible(card) && !card->isPhasedOut();
}

bool GameAction::hasIndestructible(Card* card) const {
    if (!card || !card->isInPlay()) return false;
    const auto& keywords = card->getCurrentState().getKeywords();
    for (const auto& kw : keywords) {
        if (kw == "Indestructible") return true;
    }
    return false;
}

bool GameAction::hasKeyword(Card* card, const std::string& keyword) const {
    if (!card) return false;
    const auto& keywords = card->getCurrentState().getKeywords();
    for (const auto& kw : keywords) {
        if (kw == keyword) return true;
    }
    return false;
}

// ============================================================================
// Drawing
// ============================================================================

void GameAction::drawCards(Player* player, int numCards) {
    if (!player || numCards <= 0) return;

    for (int i = 0; i < numCards; i++) {
        auto* library = player->getLibrary();
        if (!library || library->isEmpty()) {
            continue; // Empty library — can't draw
        }

        Card* card = library->top();

        // Run replacement effects on draw
        RunParams params;
        params[AbilityKey::Player] = player;
        params[AbilityKey::Card] = card;
        auto result = game_->getReplacementHandler().run(ReplacementType::Draw, std::move(params));

        if (result == ReplacementResult::Replaced || result == ReplacementResult::Skipped) {
            continue; // Draw was replaced
        }

        // Move from library to hand
        library->remove(card);
        auto* hand = player->getHand();
        hand->add(card);
        card->setZone(hand);
        card->setTurnInZone(game_->getTurnNumber());
        player->addDrawnThisTurn();

        // Fire Drawn trigger
        RunParams triggerParams;
        triggerParams[AbilityKey::Player] = player;
        triggerParams[AbilityKey::Card] = card;
        game_->getTriggerHandler().runTrigger(TriggerType::Drawn, std::move(triggerParams));
    }

    checkStateEffects();
}

// ============================================================================
// Mulligan
// ============================================================================

void GameAction::mulligan(Player* player) {
    if (!player) return;
    auto* hand = player->getHand();
    if (!hand) return;

    // Move all cards from hand back to library
    auto cards = hand->getCards();
    for (auto* card : cards) {
        hand->remove(card);
        auto* library = player->getLibrary();
        library->add(card);
        card->setZone(library);
    }

    // Shuffle library
    player->getLibrary()->shuffle();

    // Draw one fewer card
    int handSize = static_cast<int>(cards.size());
    int newHandSize = (handSize > 1) ? handSize - 1 : handSize;
    drawCards(player, newHandSize);
}

// ============================================================================
// Damage pipeline
// ============================================================================

void GameAction::dealDamage(Card* source, Card* target, int amount, bool isCombat, SpellAbility* sa) {
    if (!target || amount <= 0) return;

    // Run replacement effects
    RunParams params;
    params[AbilityKey::DamageSource] = source;
    params[AbilityKey::DamageTarget] = target;
    params[AbilityKey::DamageAmount] = amount;
    params[AbilityKey::IsCombat] = isCombat;
    if (sa) params[AbilityKey::SpellAbility] = sa;

    auto result = game_->getReplacementHandler().run(ReplacementType::DamageDone, std::move(params));
    if (result == ReplacementResult::Replaced || result == ReplacementResult::Skipped) {
        return;
    }

    // Apply damage prevention shields
    int prevented = preventDamage(target, amount, isCombat);
    int actualDamage = amount - prevented;

    // Check protection temp keywords
    if (source && actualDamage > 0) {
        for (const auto& [c, kw] : tempKeywords_) {
            if (c == target && kw.rfind("Protection.", 0) == 0) {
                // Protection prevents all damage from matching sources
                actualDamage = 0;
                break;
            }
        }
    }

    if (actualDamage > 0) {
        // Apply damage
        target->addDamageAfterPrevention(actualDamage, source ? source->getId() : 0, isCombat);
    }

    // Lifelink (based on actual damage dealt, not prevented)
    if (source && hasKeyword(source, "Lifelink") && actualDamage > 0) {
        auto* controller = source->getController();
        if (controller) {
            controller->gainLife(actualDamage);
        }
    }

    // Fire damage trigger (with actual damage amount)
    RunParams triggerParams;
    triggerParams[AbilityKey::DamageSource] = source;
    triggerParams[AbilityKey::DamageTarget] = target;
    triggerParams[AbilityKey::DamageAmount] = actualDamage;
    triggerParams[AbilityKey::IsCombat] = isCombat;
    game_->getTriggerHandler().runTrigger(TriggerType::DamageDone, std::move(triggerParams));

    checkStateEffects();
}

void GameAction::dealDamageToPlayer(Card* source, Player* target, int amount, bool isCombat, SpellAbility* sa) {
    if (!target || amount <= 0) return;

    // Run replacement effects
    RunParams params;
    params[AbilityKey::DamageSource] = source;
    params[AbilityKey::DamageTarget] = target;
    params[AbilityKey::DamageAmount] = amount;
    params[AbilityKey::IsCombat] = isCombat;
    if (sa) params[AbilityKey::SpellAbility] = sa;

    auto result = game_->getReplacementHandler().run(ReplacementType::DamageDone, std::move(params));
    if (result == ReplacementResult::Replaced || result == ReplacementResult::Skipped) {
        return;
    }

    // Apply damage prevention shields
    int prevented = preventDamageToPlayer(target, amount, isCombat);
    int actualDamage = amount - prevented;

    if (actualDamage <= 0) {
        checkStateEffects();
        return;
    }

    // Infect check
    if (source && hasKeyword(source, "Infect")) {
        target->addPoisonCounters(actualDamage);
    } else {
        target->addDamageAfterPrevention(actualDamage, source ? source->getId() : 0, isCombat);
    }

    // Lifelink (based on actual damage dealt)
    if (source && hasKeyword(source, "Lifelink")) {
        auto* controller = source->getController();
        if (controller) {
            controller->gainLife(actualDamage);
        }
    }

    // Fire damage trigger
    RunParams triggerParams;
    triggerParams[AbilityKey::DamageSource] = source;
    triggerParams[AbilityKey::DamageTarget] = target;
    triggerParams[AbilityKey::DamageAmount] = actualDamage;
    triggerParams[AbilityKey::IsCombat] = isCombat;
    game_->getTriggerHandler().runTrigger(TriggerType::DamageDone, std::move(triggerParams));

    checkStateEffects();
}

// ============================================================================
// Reveal
// ============================================================================

void GameAction::reveal(Card* card, Player* toPlayer) {
    if (!card) return;

    RunParams params;
    params[AbilityKey::Card] = card;
    game_->getTriggerHandler().runTrigger(TriggerType::Revealed, std::move(params));
}

// ============================================================================
// Discard
// ============================================================================

void GameAction::discard(Player* player, int numCards, SpellAbility* sa) {
    if (!player || numCards <= 0) return;
    auto* hand = player->getHand();
    if (!hand || hand->isEmpty()) return;

    auto cards = hand->getCards();
    for (int i = 0; i < numCards && !cards.empty(); i++) {
        // Pick a random card from hand
        static std::mt19937 rng(std::random_device{}());
        int idx = std::uniform_int_distribution<int>(0, static_cast<int>(cards.size()) - 1)(rng);
        Card* card = cards[idx];
        cards.erase(cards.begin() + idx);

        if (card) {
            // Fire Discarded trigger
            RunParams triggerParams;
            triggerParams[AbilityKey::Card] = card;
            triggerParams[AbilityKey::Player] = player;
            if (sa) triggerParams[AbilityKey::SpellAbility] = sa;
            game_->getTriggerHandler().runTrigger(TriggerType::Discarded, std::move(triggerParams));

            moveToGraveyard(card, sa);
        }
    }

    checkStateEffects();
}

// ============================================================================
// Mill
// ============================================================================

void GameAction::mill(Player* player, int numCards, SpellAbility* sa) {
    if (!player || numCards <= 0) return;
    auto* library = player->getLibrary();
    if (!library || library->isEmpty()) return;

    for (int i = 0; i < numCards; i++) {
        if (library->isEmpty()) break;
        Card* card = library->top();

        // Fire Milled trigger (before moving)
        RunParams triggerParams;
        triggerParams[AbilityKey::Card] = card;
        triggerParams[AbilityKey::Player] = player;
        if (sa) triggerParams[AbilityKey::SpellAbility] = sa;
        game_->getTriggerHandler().runTrigger(TriggerType::Milled, std::move(triggerParams));

        moveToGraveyard(card, sa);
    }

    checkStateEffects();
}

// ============================================================================
// Scry
// ============================================================================

void GameAction::scry(Player* player, int numCards) {
    if (!player || numCards <= 0) return;
    auto* library = player->getLibrary();
    if (!library || library->isEmpty()) return;

    // For now: look at top N, move all to bottom (no player choice UI yet)
    for (int i = 0; i < numCards && !library->isEmpty(); i++) {
        Card* card = library->top();
        library->remove(card);
        library->add(card, 0); // add to bottom
    }

    // Fire Scry trigger
    RunParams triggerParams;
    triggerParams[AbilityKey::Player] = player;
    game_->getTriggerHandler().runTrigger(TriggerType::Scry, std::move(triggerParams));
}

// ============================================================================
// Fight
// ============================================================================

void GameAction::fight(Card* a, Card* b, SpellAbility* sa) {
    if (!a || !b) return;

    int powerA = a->getNetPower();
    int powerB = b->getNetPower();

    // Each deals damage equal to its power to the other
    dealDamage(a, b, powerA, false, sa);
    dealDamage(b, a, powerB, false, sa);

    // Fire Fight trigger
    RunParams triggerParams;
    triggerParams[AbilityKey::Card] = a;
    // Second card via SpellAbility params
    if (sa) triggerParams[AbilityKey::SpellAbility] = sa;
    game_->getTriggerHandler().runTrigger(TriggerType::Fight, std::move(triggerParams));
}

// ============================================================================
// Token creation
// ============================================================================

void GameAction::makeToken(Player* controller, const std::string& tokenName,
                           const std::string& tokenColors, int power, int toughness,
                           const std::vector<std::string>& types, int numTokens) {
    if (!controller || numTokens <= 0) return;

    for (int i = 0; i < numTokens; i++) {
        int cardId = game_->getNextCardId();
        auto card = std::make_unique<Card>(cardId, game_);
        card->setName(tokenName);
        card->setGamePieceType(GamePieceType::Token);
        card->setOwner(controller);
        card->setController(controller, game_->getNextTimestamp());

        // Set P/T via current state
        auto& state = card->getCurrentState();
        state.setBasePower(power);
        state.setBaseToughness(toughness);

        // Set types from token types string list
        if (!types.empty()) {
            CardType ct;
            for (const auto& t : types) {
                if (t == "Creature" || t == "creature") ct.addCoreType(CoreType::Creature);
                else if (t == "Artifact" || t == "artifact") ct.addCoreType(CoreType::Artifact);
                else if (t == "Enchantment" || t == "enchantment") ct.addCoreType(CoreType::Enchantment);
                else if (t == "Planeswalker" || t == "planeswalker") ct.addCoreType(CoreType::Planeswalker);
                else if (t == "Land" || t == "land") ct.addCoreType(CoreType::Land);
                else ct.addSubtype(t);
            }
            state.setType(ct);
        } else {
            // Default token type
            CardType ct;
            ct.addCoreType(CoreType::Creature);
            state.setType(ct);
        }

        // Move to battlefield
        Card* rawCard = card.get();
        game_->addCard(std::move(card));
        moveToPlay(rawCard, nullptr);

        // Fire TokenCreated trigger
        RunParams triggerParams;
        triggerParams[AbilityKey::Card] = rawCard;
        triggerParams[AbilityKey::Player] = controller;
        game_->getTriggerHandler().runTrigger(TriggerType::TokenCreated, std::move(triggerParams));
    }

    checkStateEffects();
}

// ============================================================================
// Monarch / Initiative
// ============================================================================

void GameAction::becomeMonarch(Player* player) {
    if (!player) return;
    player->setMonarch(true);
    game_->setMonarch(player);

    RunParams params;
    params[AbilityKey::Player] = player;
    game_->getTriggerHandler().runTrigger(TriggerType::BecomeMonarch, std::move(params));
}

void GameAction::takeInitiative(Player* player) {
    if (!player) return;
    player->setInitiative(true);
    game_->setInitiative(player);

    RunParams params;
    params[AbilityKey::Player] = player;
    game_->getTriggerHandler().runTrigger(TriggerType::TakesInitiative, std::move(params));
}

// ============================================================================
// Game initialization
// ============================================================================

void GameAction::startGame(Player* firstPlayer) {
    game_->setStage(GameStage::Mulligan);
    game_->setStartingPlayer(firstPlayer);
    game_->setActivePlayer(firstPlayer);

    // Draw opening hands
    for (auto* player : game_->getPlayers()) {
        drawCards(player, 7);
    }

    // Mulligan prompt (each player decides)
    for (auto* player : game_->getPlayers()) {
        PlayerController* ctrl = player->getController();
        if (ctrl) {
            bool wantsMulligan = ctrl->chooseBoolean(
                player->getName() + ": Mulligan?");
            if (wantsMulligan) {
                mulligan(player);
            }
        }
    }

    // Fire TurnBegin trigger
    RunParams params;
    params[AbilityKey::Player] = firstPlayer;
    game_->getTriggerHandler().runTrigger(TriggerType::TurnBegin, std::move(params));

    // Set to play and start phase system
    game_->setStage(GameStage::Play);
    game_->getPhaseHandler().setupFirstTurn(firstPlayer);
}

// ============================================================================
// Damage prevention
// ============================================================================

void GameAction::addDamageShield(const DamageShield& shield) {
    damageShields_.push_back(shield);
}

void GameAction::clearDamageShields() {
    damageShields_.clear();
}

int GameAction::preventDamage(Card* target, int amount, bool isCombat) {
    int remaining = amount;
    for (auto it = damageShields_.begin(); it != damageShields_.end() && remaining > 0; ) {
        auto& shield = *it;

        // Check combat-only filter
        if (shield.combatOnly && !isCombat) { ++it; continue; }

        // Check target match: shield must match this card OR be global (null)
        if (shield.targetCard != nullptr && shield.targetCard != target) { ++it; continue; }
        if (shield.targetCard == nullptr && shield.targetPlayer != nullptr) { ++it; continue; }

        if (shield.amount == 0) {
            // Unlimited prevention (e.g., Fog)
            remaining = 0;
            break;
        } else {
            int prevented = std::min(remaining, shield.amount);
            remaining -= prevented;
            shield.amount -= prevented;
            if (shield.amount <= 0) {
                it = damageShields_.erase(it);
            } else {
                ++it;
            }
        }
    }
    return amount - remaining;
}

int GameAction::preventDamageToPlayer(Player* target, int amount, bool isCombat) {
    int remaining = amount;
    for (auto it = damageShields_.begin(); it != damageShields_.end() && remaining > 0; ) {
        auto& shield = *it;

        if (shield.combatOnly && !isCombat) { ++it; continue; }

        // Check target match: shield must match this player OR be global
        if (shield.targetPlayer != nullptr && shield.targetPlayer != target) { ++it; continue; }
        if (shield.targetPlayer == nullptr && shield.targetCard != nullptr) { ++it; continue; }

        if (shield.amount == 0) {
            remaining = 0;
            break;
        } else {
            int prevented = std::min(remaining, shield.amount);
            remaining -= prevented;
            shield.amount -= prevented;
            if (shield.amount <= 0) {
                it = damageShields_.erase(it);
            } else {
                ++it;
            }
        }
    }
    return amount - remaining;
}

// ============================================================================
// Regeneration shields
// ============================================================================

void GameAction::addRegenShield(Card* card) {
    regenShields_.push_back({card});
}

void GameAction::clearRegenShields() {
    regenShields_.clear();
}

bool GameAction::hasRegenShield(Card* card) const {
    for (const auto& rs : regenShields_) {
        if (rs.target == card) return true;
    }
    return false;
}

void GameAction::consumeRegenShield(Card* card) {
    for (auto it = regenShields_.begin(); it != regenShields_.end(); ++it) {
        if (it->target == card) {
            regenShields_.erase(it);
            return;
        }
    }
}

// ============================================================================
// Temporary keywords
// ============================================================================

void GameAction::addTempKeyword(Card* card, const std::string& keyword) {
    tempKeywords_.emplace_back(card, keyword);
}

void GameAction::clearTempKeywords() {
    tempKeywords_.clear();
}

bool GameAction::hasTempKeyword(Card* card, const std::string& keyword) const {
    for (const auto& [c, kw] : tempKeywords_) {
        if (c == card && kw == keyword) return true;
    }
    return false;
}

// ============================================================================
// Temporary PT boosts
// ============================================================================

void GameAction::addTempPTBoost(Card* card, int power, int toughness) {
    long ts = game_ ? game_->getNextTimestamp() : 0;
    card->addPTBoost(power, toughness, ts);
    tempPTBoosts_.emplace_back(card, ts);
}

void GameAction::clearTempPTBoosts() {
    for (const auto& [card, ts] : tempPTBoosts_) {
        if (card) {
            card->removePTBoost(ts);
        }
    }
    tempPTBoosts_.clear();
}

} // namespace forge
