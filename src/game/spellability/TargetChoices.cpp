#include "game/spellability/TargetChoices.h"
#include "game/Card.h"
#include "game/Player.h"

#include <algorithm>

namespace forge {

std::string TargetChoices::toString() const {
    std::string result = "Targets(";
    result += std::to_string(size()) + "):";
    for (auto* c : targetCards_) {
        result += " Card:";
        if (c) result += c->getName();
        else result += "null";
    }
    for (auto* p : targetPlayers_) {
        result += " Player:";
        if (p) result += p->getName();
        else result += "null";
    }
    for ([[maybe_unused]] auto* sa : targetSAs_) {
        result += " SA";
    }
    return result;
}

bool TargetChoices::hasLegalTargets() const {
    // Check card targets — must not be null or phased out
    for (auto* card : targetCards_) {
        if (!card) return false;
        if (card->isPhasedOut()) return false;
    }

    // Check player targets — must not be null
    for (auto* player : targetPlayers_) {
        if (!player) return false;
        if (player->hasLost()) return false;
    }

    return true;
}

void TargetChoices::removeBadTargets() {
    // Remove null or phased-out cards
    targetCards_.erase(
        std::remove_if(targetCards_.begin(), targetCards_.end(),
            [](Card* c) { return !c || c->isPhasedOut(); }),
        targetCards_.end());

    // Remove null or lost players
    targetPlayers_.erase(
        std::remove_if(targetPlayers_.begin(), targetPlayers_.end(),
            [](Player* p) { return !p || p->hasLost(); }),
        targetPlayers_.end());
}

} // namespace forge
