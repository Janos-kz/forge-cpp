#include "game/trigger/Triggers.h"
#include "game/Card.h"
#include "game/Player.h"

namespace forge {

// ============================================================
// TriggerAttacks
// ============================================================

bool TriggerAttacks::performTest(const RunParams& runParams) const {
    auto attackerIt = runParams.find(AbilityKey::Attacker);
    if (attackerIt == runParams.end()) return false;

    // If ValidCard filter is set, check the attacker
    if (hasParam("ValidCard")) {
        // Future: apply card filter
    }

    return true;
}

void TriggerAttacks::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto it = runParams.find(AbilityKey::Attacker);
    if (it != runParams.end()) {
        try {
            auto* card = std::any_cast<Card*>(it->second);
            if (card) sa->setParam("TriggeringCard", card->getName());
        } catch (...) {}
    }
    auto defIt = runParams.find(AbilityKey::Defender);
    if (defIt != runParams.end()) {
        try {
            auto* player = std::any_cast<Player*>(defIt->second);
            if (player) sa->setParam("TriggeringDefender", player->getName());
        } catch (...) {}
    }
}

std::string TriggerAttacks::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerDamageDone
// ============================================================

bool TriggerDamageDone::performTest(const RunParams& runParams) const {
    auto srcIt = runParams.find(AbilityKey::DamageSource);
    if (srcIt != runParams.end() && hasParam("ValidSource")) {
        // Future: apply source filter
    }

    auto tgtIt = runParams.find(AbilityKey::DamageTarget);
    if (tgtIt != runParams.end() && hasParam("ValidTarget")) {
        // Future: apply target filter
    }

    if (hasParam("CombatDamage")) {
        auto combatIt = runParams.find(AbilityKey::IsCombat);
        if (combatIt != runParams.end()) {
            try {
                if (!std::any_cast<bool>(combatIt->second)) return false;
            } catch (...) {}
        }
    }

    return true;
}

void TriggerDamageDone::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto dmgIt = runParams.find(AbilityKey::DamageAmount);
    if (dmgIt != runParams.end()) {
        try {
            sa->setParam("TriggeringDamageAmount", std::to_string(std::any_cast<int>(dmgIt->second)));
        } catch (...) {}
    }
    auto srcIt = runParams.find(AbilityKey::DamageSource);
    if (srcIt != runParams.end()) {
        try {
            auto* entity = std::any_cast<Card*>(srcIt->second);
            if (entity) sa->setParam("TriggeringDamageSource", entity->getName());
        } catch (...) {
            try {
                auto* player = std::any_cast<Player*>(srcIt->second);
                if (player) sa->setParam("TriggeringDamageSource", player->getName());
            } catch (...) {}
        }
    }
}

std::string TriggerDamageDone::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerLifeGained
// ============================================================

bool TriggerLifeGained::performTest(const RunParams& runParams) const {
    auto playerIt = runParams.find(AbilityKey::Player);
    if (playerIt != runParams.end() && hasParam("ValidPlayer")) {
        // Future: apply player filter
    }
    return true;
}

void TriggerLifeGained::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto amtIt = runParams.find(AbilityKey::LifeAmount);
    if (amtIt != runParams.end()) {
        try {
            sa->setParam("TriggeringLifeAmount", std::to_string(std::any_cast<int>(amtIt->second)));
        } catch (...) {}
    }
    auto playerIt = runParams.find(AbilityKey::Player);
    if (playerIt != runParams.end()) {
        try {
            auto* player = std::any_cast<Player*>(playerIt->second);
            if (player) sa->setParam("TriggeringPlayer", player->getName());
        } catch (...) {}
    }
}

std::string TriggerLifeGained::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerDestroyed
// ============================================================

bool TriggerDestroyed::performTest(const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end() && hasParam("ValidCard")) {
        // Future: apply card filter
    }
    return true;
}

void TriggerDestroyed::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end()) {
        try {
            auto* card = std::any_cast<Card*>(cardIt->second);
            if (card) sa->setParam("TriggeringCard", card->getName());
        } catch (...) {}
    }
}

std::string TriggerDestroyed::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerPhase
// ============================================================

bool TriggerPhase::performTest(const RunParams& runParams) const {
    auto phaseIt = runParams.find(AbilityKey::Phase);
    if (phaseIt != runParams.end() && hasParam("Phase")) {
        // Future: compare phases
    }
    return true;
}

void TriggerPhase::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto playerIt = runParams.find(AbilityKey::Player);
    if (playerIt != runParams.end()) {
        try {
            auto* player = std::any_cast<Player*>(playerIt->second);
            if (player) sa->setParam("TriggeringPlayer", player->getName());
        } catch (...) {}
    }
}

std::string TriggerPhase::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerDrawn
// ============================================================

bool TriggerDrawn::performTest(const RunParams& runParams) const {
    auto playerIt = runParams.find(AbilityKey::Player);
    if (playerIt != runParams.end() && hasParam("ValidPlayer")) {
        // Future: apply player filter
    }
    return true;
}

void TriggerDrawn::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end()) {
        try {
            auto* card = std::any_cast<Card*>(cardIt->second);
            if (card) sa->setParam("TriggeringCard", card->getName());
        } catch (...) {}
    }
    auto playerIt = runParams.find(AbilityKey::Player);
    if (playerIt != runParams.end()) {
        try {
            auto* player = std::any_cast<Player*>(playerIt->second);
            if (player) sa->setParam("TriggeringPlayer", player->getName());
        } catch (...) {}
    }
}

std::string TriggerDrawn::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerTaps / TriggerUntaps
// ============================================================

bool TriggerTaps::performTest(const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end() && hasParam("ValidCard")) {
        // Future: apply card filter
    }
    return true;
}
void TriggerTaps::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end()) {
        try {
            auto* card = std::any_cast<Card*>(cardIt->second);
            if (card) sa->setParam("TriggeringCard", card->getName());
        } catch (...) {}
    }
}
std::string TriggerTaps::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

bool TriggerUntaps::performTest(const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end() && hasParam("ValidCard")) {
        // Future: apply card filter
    }
    return true;
}
void TriggerUntaps::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end()) {
        try {
            auto* card = std::any_cast<Card*>(cardIt->second);
            if (card) sa->setParam("TriggeringCard", card->getName());
        } catch (...) {}
    }
}
std::string TriggerUntaps::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerTokenCreated
// ============================================================

bool TriggerTokenCreated::performTest(const RunParams& runParams) const {
    if (hasParam("ValidToken")) {
        // Future: apply token filter
    }
    return true;
}
void TriggerTokenCreated::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto playerIt = runParams.find(AbilityKey::Player);
    if (playerIt != runParams.end()) {
        try {
            auto* player = std::any_cast<Player*>(playerIt->second);
            if (player) sa->setParam("TriggeringPlayer", player->getName());
        } catch (...) {}
    }
}
std::string TriggerTokenCreated::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerBecomeMonarch
// ============================================================

bool TriggerBecomeMonarch::performTest(const RunParams& runParams) const {
    auto playerIt = runParams.find(AbilityKey::Player);
    if (playerIt != runParams.end() && hasParam("ValidPlayer")) {
        // Future: apply player filter
    }
    return true;
}
void TriggerBecomeMonarch::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto playerIt = runParams.find(AbilityKey::Player);
    if (playerIt != runParams.end()) {
        try {
            auto* player = std::any_cast<Player*>(playerIt->second);
            if (player) sa->setParam("TriggeringPlayer", player->getName());
        } catch (...) {}
    }
}
std::string TriggerBecomeMonarch::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerExplores
// ============================================================

bool TriggerExplores::performTest(const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end() && hasParam("ValidCard")) {
        // Future: apply card filter
    }
    return true;
}
void TriggerExplores::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end()) {
        try {
            auto* card = std::any_cast<Card*>(cardIt->second);
            if (card) sa->setParam("TriggeringCard", card->getName());
        } catch (...) {}
    }
}
std::string TriggerExplores::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerScry
// ============================================================

bool TriggerScry::performTest(const RunParams& runParams) const {
    auto playerIt = runParams.find(AbilityKey::Player);
    if (playerIt != runParams.end() && hasParam("ValidPlayer")) {
        // Future: apply player filter
    }
    return true;
}
void TriggerScry::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto playerIt = runParams.find(AbilityKey::Player);
    if (playerIt != runParams.end()) {
        try {
            auto* player = std::any_cast<Player*>(playerIt->second);
            if (player) sa->setParam("TriggeringPlayer", player->getName());
        } catch (...) {}
    }
}
std::string TriggerScry::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerTransformed
// ============================================================

bool TriggerTransformed::performTest(const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end() && hasParam("ValidCard")) {
        // Future: apply card filter
    }
    return true;
}
void TriggerTransformed::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end()) {
        try {
            auto* card = std::any_cast<Card*>(cardIt->second);
            if (card) sa->setParam("TriggeringCard", card->getName());
        } catch (...) {}
    }
}
std::string TriggerTransformed::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerAlways
// ============================================================

bool TriggerAlways::performTest(const RunParams& /*runParams*/) const {
    return requirementsCheck(nullptr); // always tests, checked via requirements
}
void TriggerAlways::setTriggeringObjects([[maybe_unused]] SpellAbility* sa, const RunParams& /*runParams*/) const {}
std::string TriggerAlways::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerCounterAdded
// ============================================================

bool TriggerCounterAdded::performTest(const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end() && hasParam("ValidCard")) {
        // Future: apply card filter
    }
    return true;
}
void TriggerCounterAdded::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto cardIt = runParams.find(AbilityKey::Card);
    if (cardIt != runParams.end()) {
        try {
            auto* card = std::any_cast<Card*>(cardIt->second);
            if (card) sa->setParam("TriggeringCard", card->getName());
        } catch (...) {}
    }
}
std::string TriggerCounterAdded::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

// ============================================================
// TriggerFight
// ============================================================

bool TriggerFight::performTest(const RunParams& runParams) const {
    auto fighterIt = runParams.find(AbilityKey::Fighter);
    if (fighterIt != runParams.end() && hasParam("ValidCard")) {
        // Future: apply card filter
    }
    return true;
}
void TriggerFight::setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const {
    auto fighterIt = runParams.find(AbilityKey::Fighter);
    if (fighterIt != runParams.end()) {
        try {
            auto* card = std::any_cast<Card*>(fighterIt->second);
            if (card) sa->setParam("TriggeringCard", card->getName());
        } catch (...) {}
    }
}
std::string TriggerFight::getImportantStackObjects([[maybe_unused]] SpellAbility* sa) const { return ""; }

} // namespace forge
