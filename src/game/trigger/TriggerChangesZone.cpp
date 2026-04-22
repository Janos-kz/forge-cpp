#include "game/trigger/TriggerChangesZone.h"
#include "game/Card.h"
#include "game/Player.h"

namespace forge {

// ============================================================
// TriggerChangesZone
// ============================================================

bool TriggerChangesZone::performTest(const RunParams& runParams) const {
    // Check origin zone if specified
    auto originIt = runParams.find(AbilityKey::Origin);
    if (hasParam("Origin") && originIt != runParams.end()) {
        // Future: parse zone name and compare
    }

    // Check destination zone if specified
    auto destIt = runParams.find(AbilityKey::Destination);
    if (hasParam("Destination") && destIt != runParams.end()) {
        // Future: parse zone name and compare
    }

    // Check card filter (ValidCard parameter)
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end()) {
        // Future: apply ValidCard filter
        // For now, always match
    }

    return true;
}

void TriggerChangesZone::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end()) {
        try {
            auto* card = std::any_cast<Card*>(cardIt->second);
            if (card) {
                sa->setParam("TriggeringCard", card->getName());
            }
        } catch (...) {}
    }

    auto playerIt = runParams.find(AbilityKey::Player);
    if (playerIt != runParams.end()) {
        try {
            auto* player = std::any_cast<Player*>(playerIt->second);
            if (player) {
                sa->setParam("TriggeringPlayer", player->getName());
            }
        } catch (...) {}
    }
}

std::string TriggerChangesZone::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const {
    return "";
}

// ============================================================
// TriggerSpellAbilityCastOrCopy
// ============================================================

bool TriggerSpellAbilityCastOrCopy::performTest(const RunParams& runParams) const {
    // Check spell type filters
    auto saIt = runParams.find(AbilityKey::SpellAbility);
    if (saIt != runParams.end() && hasParam("ValidSA")) {
        // Future: apply ValidSA filter
    }

    return true;
}

void TriggerSpellAbilityCastOrCopy::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto saIt = runParams.find(AbilityKey::SpellAbility);
    if (saIt != runParams.end()) {
        try {
            auto* spellAbility = std::any_cast<SpellAbility*>(saIt->second);
            if (spellAbility) {
                sa->setParam("TriggeringSA", spellAbility->getDescription());
            }
        } catch (...) {}
    }

    auto playerIt = runParams.find(AbilityKey::Player);
    if (playerIt != runParams.end()) {
        try {
            auto* player = std::any_cast<Player*>(playerIt->second);
            if (player) {
                sa->setParam("TriggeringPlayer", player->getName());
            }
        } catch (...) {}
    }
}

std::string TriggerSpellAbilityCastOrCopy::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const {
    return "";
}

} // namespace forge
