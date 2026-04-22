#include "game/Zone.h"
#include "game/Card.h"
#include "game/Game.h"
#include "game/Player.h"

namespace forge {

// ============================================================================
// Zone base class
// ============================================================================

Zone::Zone(ZoneType type, Game* game)
    : zoneType_(type), game_(game) {}

void Zone::add(Card* card) {
    cards_.push_back(card);
}

void Zone::add(Card* card, int index) {
    if (index < 0 || index >= static_cast<int>(cards_.size())) {
        cards_.push_back(card);
    } else {
        cards_.insert(cards_.begin() + index, card);
    }
}

void Zone::remove(Card* card) {
    auto it = std::find(cards_.begin(), cards_.end(), card);
    if (it != cards_.end()) {
        cards_.erase(it);
    }
}

bool Zone::contains(Card* card) const {
    return std::find(cards_.begin(), cards_.end(), card) != cards_.end();
}

Card* Zone::get(int index) const {
    if (index < 0 || index >= static_cast<int>(cards_.size())) return nullptr;
    return cards_[index];
}

void Zone::reorder(Card* card, int index) {
    remove(card);
    if (index < 0 || index >= static_cast<int>(cards_.size())) {
        cards_.push_back(card);
    } else {
        cards_.insert(cards_.begin() + index, card);
    }
}

void Zone::shuffle() {
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(cards_.begin(), cards_.end(), g);
}

void Zone::resetCardsAddedThisTurn() {
    // Placeholder for card-addition-per-turn tracking
}

// ============================================================================
// PlayerZone
// ============================================================================

PlayerZone::PlayerZone(ZoneType type, Player* player, Game* game)
    : Zone(type, game), player_(player) {}

void PlayerZone::add(Card* card) {
    Zone::add(card);
    // Future: set summoning sickness if applicable
}

void PlayerZone::add(Card* card, int index) {
    Zone::add(card, index);
}

// ============================================================================
// BattlefieldZone
// ============================================================================

BattlefieldZone::BattlefieldZone(Player* player, Game* game)
    : PlayerZone(ZoneType::Battlefield, player, game) {}

void BattlefieldZone::add(Card* card) {
    PlayerZone::add(card);
    // Future: set summoning sickness via trigger_ flag
}

void BattlefieldZone::add(Card* card, int index) {
    PlayerZone::add(card, index);
}

std::vector<Card*> BattlefieldZone::getCards(bool excludePhasedOut) const {
    if (!excludePhasedOut) return cards_;
    std::vector<Card*> result;
    for (auto* c : cards_) {
        // Future: check c->isPhasedOut()
        result.push_back(c);
    }
    return result;
}

void BattlefieldZone::addToMelded(Card* card) {
    remove(card);
    meldedCards_.push_back(card);
}

void BattlefieldZone::removeFromMelded(Card* card) {
    auto it = std::find(meldedCards_.begin(), meldedCards_.end(), card);
    if (it != meldedCards_.end()) {
        meldedCards_.erase(it);
    }
}

} // namespace forge
