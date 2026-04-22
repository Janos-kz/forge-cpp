#include "game/Game.h"

namespace forge {

Game::Game()
    : stackZone_(ZoneType::Stack, this), stack_(this), triggerHandler_(this),
      replacementHandler_(this), staticAbilityHandler_(this), action_(this) {
    // PhaseHandler must be constructed in body (not initializer list)
    // because it takes Game* and all other members must be initialized first
    phaseHandler_ = std::make_unique<PhaseHandler>(this);
}

// ============================================================================
// Players
// ============================================================================

void Game::addPlayer(Player* player) {
    allPlayers_.push_back(player);
    ingamePlayers_.push_back(player);
}

Player* Game::getPlayer(int index) const {
    if (index < 0 || index >= static_cast<int>(ingamePlayers_.size())) return nullptr;
    return ingamePlayers_[index];
}

Player* Game::getPlayerById(int id) const {
    for (auto* p : allPlayers_) {
        if (p->getId() == id) return p;
    }
    return nullptr;
}

Player* Game::getNextPlayerAfter(Player* player) {
    if (ingamePlayers_.empty()) return nullptr;
    auto it = std::find(ingamePlayers_.begin(), ingamePlayers_.end(), player);
    if (it == ingamePlayers_.end()) return ingamePlayers_[0];
    ++it;
    if (it == ingamePlayers_.end()) return ingamePlayers_[0];
    return *it;
}

std::vector<Player*> Game::getPlayersInTurnOrder() const {
    return ingamePlayers_;
}

// ============================================================================
// Game flow
// ============================================================================

void Game::setGameOver(GameEndReason reason) {
    stage_ = GameStage::GameOver;
    outcome_.setWinCondition(reason);
    outcome_.setLastTurnNumber(turnNumber_);
}

// ============================================================================
// Card lookup
// ============================================================================

Card* Game::getCardById(int id) {
    for (auto& c : allCards_) {
        if (c->getId() == id) return c.get();
    }
    return nullptr;
}

const Card* Game::getCardById(int id) const {
    for (const auto& c : allCards_) {
        if (c->getId() == id) return c.get();
    }
    return nullptr;
}

void Game::addCard(std::unique_ptr<Card> card) {
    if (card) {
        allCards_.push_back(std::move(card));
    }
}

// ============================================================================
// State snapshots
// ============================================================================

void Game::stashLastStateBattlefield() {
    // Future: snapshot all cards on battlefield for LKI
}

void Game::stashLastStateGraveyard() {
    // Future: snapshot all cards in graveyards for LKI
}

// ============================================================================
// Player lifecycle
// ============================================================================

void Game::onPlayerLost(Player* p) {
    auto it = std::find(ingamePlayers_.begin(), ingamePlayers_.end(), p);
    if (it != ingamePlayers_.end()) {
        ingamePlayers_.erase(it);
    }
    auto lit = std::find(lostPlayers_.begin(), lostPlayers_.end(), p);
    if (lit == lostPlayers_.end()) {
        lostPlayers_.push_back(p);
    }
}

// ============================================================================
// Phase accessors
// ============================================================================

PhaseType Game::getPhase() const {
    return phaseHandler_ ? phaseHandler_->getPhase() : PhaseType::Untap;
}

Player* Game::getPriorityPlayer() const {
    return phaseHandler_ ? phaseHandler_->getPriorityPlayer() : nullptr;
}

// ============================================================================
// Display
// ============================================================================

std::string Game::toString() const {
    std::string result = "Game (turn " + std::to_string(turnNumber_) + ")";
    for (auto* p : ingamePlayers_) {
        result += "\n  " + p->toString();
    }
    return result;
}

} // namespace forge
