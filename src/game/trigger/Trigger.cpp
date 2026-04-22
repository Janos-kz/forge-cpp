#include "game/trigger/Trigger.h"
#include "game/Game.h"
#include "game/Card.h"
#include "game/Player.h"
#include "game/PhaseType.h"
#include "util/TextUtil.h"

#include <stdexcept>

namespace forge {

int Trigger::nextId_ = 0;

void Trigger::setOverridingAbility(std::unique_ptr<SpellAbility> sa) {
    overridingAbility_ = std::move(sa);
    if (overridingAbility_ && hostCard_) {
        overridingAbility_->setHostCard(hostCard_);
    }
}

std::string Trigger::getParam(const std::string& key) const {
    auto it = params_.find(key);
    return (it != params_.end()) ? it->second : "";
}

std::string Trigger::getParam(const std::string& key, const std::string& defaultVal) const {
    auto it = params_.find(key);
    return (it != params_.end()) ? it->second : defaultVal;
}

int Trigger::getIntParam(const std::string& key, int defaultVal) const {
    auto it = params_.find(key);
    if (it == params_.end()) return defaultVal;
    try { return std::stoi(it->second); }
    catch (...) { return defaultVal; }
}

bool Trigger::hasParam(const std::string& key) const {
    return params_.count(key) > 0;
}

std::string Trigger::getSVar(const std::string& key) const {
    auto it = svars_.find(key);
    return (it != svars_.end()) ? it->second : "";
}

bool Trigger::isStatic() const {
    return hasParam("Static");
}

bool Trigger::looksBackInTime() const {
    switch (mode_) {
        case TriggerType::Destroyed:
        case TriggerType::Sacrificed:
        case TriggerType::SacrificedOnce:
        case TriggerType::Exploited:
        case TriggerType::Devoured:
            return true;
        case TriggerType::ChangesZone:
            // Only when from Battlefield
            return getParam("Origin") == "Battlefield";
        default:
            return false;
    }
}

bool Trigger::checkActivationLimit() const {
    if (activationLimit_ > 0 && timesActivatedThisTurn_ >= activationLimit_) return false;
    if (gameActivationLimit_ > 0 && timesActivatedThisGame_ >= gameActivationLimit_) return false;
    return true;
}

bool Trigger::zonesCheck(ZoneType hostZone) const {
    if (validHostZones_.empty()) return true; // any zone is valid
    return validHostZones_.count(hostZone) > 0;
}

bool Trigger::phasesCheck(Game* game) const {
    // Phase restriction
    if (hasParam("Phase")) {
        // Future: parse phase name and check against current phase
    }

    // PlayerTurn restriction
    if (hasParam("PlayerTurn")) {
        // Future: check if it's the specified player's turn
    }

    // NotPlayerTurn restriction
    if (hasParam("NotPlayerTurn")) {
        // Future: check if it's NOT the specified player's turn
    }

    // OpponentTurn restriction
    if (hasParam("OpponentTurn")) {
        // Future: check if it's the opponent of host card's controller's turn
    }

    // FirstUpkeep restriction
    if (hasParam("FirstUpkeep")) {
        // Future: check if this is the first upkeep of the game
    }

    return true;
}

bool Trigger::requirementsCheck(Game* game) const {
    // Common requirements check
    // Future: implement Metalcraft, Delirium, Threshold, Hellbent, etc.
    // For now, always pass
    (void)game;
    return true;
}

std::string Trigger::toString() const {
    std::string result = "Trigger#" + std::to_string(id_) + " ";
    result += triggerTypeToString(mode_);
    if (hostCard_) {
        result += " on " + hostCard_->getName();
    }
    return result;
}

} // namespace forge
