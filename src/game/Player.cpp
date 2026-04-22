#include "game/Player.h"
#include "game/Game.h"
#include "game/Zone.h"
#include "game/Card.h"

namespace forge {

// All zone types a player owns (matching Forge's Player.ALL_ZONES)
static const std::vector<ZoneType> ALL_PLAYER_ZONES = {
    ZoneType::Battlefield, ZoneType::Library, ZoneType::Graveyard, ZoneType::Hand,
    ZoneType::Exile, ZoneType::Command, ZoneType::Ante, ZoneType::Sideboard,
    ZoneType::PlanarDeck, ZoneType::SchemeDeck, ZoneType::AttractionDeck,
    ZoneType::ContraptionDeck, ZoneType::Junkyard, ZoneType::Merged,
    ZoneType::Subgame, ZoneType::None
};

Player::Player(const std::string& name, Game* game, int id)
    : game_(game) {
    id_ = id;
    name_ = name;

    // Create all player zones
    for (ZoneType zt : ALL_PLAYER_ZONES) {
        if (zt == ZoneType::Battlefield) {
            zones_[zt] = std::make_unique<BattlefieldZone>(this, game);
        } else {
            zones_[zt] = std::make_unique<PlayerZone>(zt, this, game);
        }
    }
}

// ============================================================================
// GameEntity interface
// ============================================================================

GameEntityView* Player::getView() {
    return nullptr; // placeholder
}

int Player::addDamageAfterPrevention(int amount, int sourceCardId, bool isCombat) {
    // Direct life loss (infect/poison handled at caller level)
    lifeLostThisTurn_ += amount;
    life_ -= amount;
    return amount;
}

// ============================================================================
// Life
// ============================================================================

bool Player::setLife(int newLife) {
    int delta = newLife - life_;
    life_ = newLife;
    if (delta > 0) {
        lifeGainedThisTurn_ += delta;
    } else if (delta < 0) {
        lifeLostThisTurn_ += (-delta);
    }
    return true;
}

bool Player::gainLife(int amount) {
    if (amount <= 0) return true;
    life_ += amount;
    lifeGainedThisTurn_ += amount;
    return true;
}

bool Player::loseLife(int amount) {
    if (amount <= 0) return true;
    life_ -= amount;
    lifeLostThisTurn_ += amount;
    return true;
}

bool Player::payLife(int amount) {
    if (life_ < amount) return false;
    life_ -= amount;
    lifeLostThisTurn_ += amount;
    return true;
}

// ============================================================================
// Poison
// ============================================================================

void Player::addPoisonCounters(int amount) {
    poisonCounters_ += amount;
}

void Player::removePoisonCounters(int amount) {
    poisonCounters_ -= amount;
    if (poisonCounters_ < 0) poisonCounters_ = 0;
}

// ============================================================================
// Commander
// ============================================================================

void Player::addCommander(Card* c) {
    commanders_.push_back(c);
}

void Player::removeCommander(Card* c) {
    auto it = std::find(commanders_.begin(), commanders_.end(), c);
    if (it != commanders_.end()) {
        commanders_.erase(it);
    }
}

bool Player::isCommander(Card* c) const {
    return std::find(commanders_.begin(), commanders_.end(), c) != commanders_.end();
}

int Player::getCommanderDamage(Card* commander) const {
    if (!commander) return 0;
    auto it = commanderDamage_.find(commander->getId());
    return (it != commanderDamage_.end()) ? it->second : 0;
}

void Player::addCommanderDamage(Card* commander, int damage) {
    if (!commander) return;
    commanderDamage_[commander->getId()] += damage;
}

bool Player::hasTakenCommanderDamageFrom(Card* commander) const {
    if (!commander) return false;
    return commanderDamage_.count(commander->getId()) > 0;
}

// ============================================================================
// Win/Loss
// ============================================================================

void Player::lose(GameLossReason reason) {
    if (cantLose_) return;
    lost_ = true;
    lossReason_ = reason;
}

void Player::concede() {
    lose(GameLossReason::Conceded);
}

void Player::altWin() {
    won_ = true;
}

// ============================================================================
// Zones
// ============================================================================

PlayerZone* Player::getZone(ZoneType zt) {
    auto it = zones_.find(zt);
    return (it != zones_.end()) ? it->second.get() : nullptr;
}

const PlayerZone* Player::getZone(ZoneType zt) const {
    auto it = zones_.find(zt);
    return (it != zones_.end()) ? it->second.get() : nullptr;
}

std::vector<Card*> Player::getCardsIn(ZoneType zt) const {
    auto it = zones_.find(zt);
    if (it == zones_.end()) return {};
    return it->second->getCards();
}

// ============================================================================
// Convenience zone accessors
// ============================================================================

PlayerZone* Player::getLibrary() const { return const_cast<PlayerZone*>(getZone(ZoneType::Library)); }
PlayerZone* Player::getHand() const { return const_cast<PlayerZone*>(getZone(ZoneType::Hand)); }
PlayerZone* Player::getGraveyard() const { return const_cast<PlayerZone*>(getZone(ZoneType::Graveyard)); }
PlayerZone* Player::getBattlefield() const { return const_cast<PlayerZone*>(getZone(ZoneType::Battlefield)); }
PlayerZone* Player::getExile() const { return const_cast<PlayerZone*>(getZone(ZoneType::Exile)); }
PlayerZone* Player::getCommand() const { return const_cast<PlayerZone*>(getZone(ZoneType::Command)); }

// ============================================================================
// Per-turn cleanup
// ============================================================================

void Player::onCleanupPhase() {
    numDrawnThisTurn_ = 0;
    landsPlayedThisTurn_ = 0;
    spellsCastThisTurn_ = 0;
    lifeLostThisTurn_ = 0;
    lifeGainedThisTurn_ = 0;
    resetDamageReceived();
}

// ============================================================================
// Display
// ============================================================================

std::string Player::toString() const {
    return name_ + " (life=" + std::to_string(life_) +
           ", poison=" + std::to_string(poisonCounters_) +
           ", team=" + std::to_string(teamNumber_) + ")";
}

} // namespace forge
