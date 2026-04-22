#include "game/staticability/StaticAbility.h"
#include "game/Card.h"
#include "game/Game.h"
#include "game/action/GameAction.h"
#include <algorithm>

namespace forge {

int StaticAbility::nextId_ = 0;

std::string StaticAbility::getParam(const std::string& key) const {
    auto it = params_.find(key);
    return (it != params_.end()) ? it->second : "";
}

int StaticAbility::getIntParam(const std::string& key, int defaultVal) const {
    auto it = params_.find(key);
    if (it == params_.end()) return defaultVal;
    try { return std::stoi(it->second); }
    catch (...) { return defaultVal; }
}

bool StaticAbility::hasParam(const std::string& key) const {
    return params_.count(key) > 0;
}

bool StaticAbility::appliesTo(const Card* card) const {
    if (!active_ || !card) return false;

    // If affected card is set, only apply to that specific card
    if (affectedCard_ && affectedCard_ != card) return false;

    // Future: check ValidCard, ValidCreature, etc. filters
    // For now, always apply (to be refined)

    return true;
}

std::string StaticAbility::toString() const {
    std::string result = "StaticAbility#" + std::to_string(id_);
    result += " ";
    result += staticAbilityTypeToString(type_);
    if (hostCard_) {
        result += " from " + hostCard_->getName();
    }
    return result;
}

// ============================================================================
// StaticAbilityHandler
// ============================================================================

StaticAbilityHandler::StaticAbilityHandler(Game* game)
    : game_(game) {}

void StaticAbilityHandler::registerStaticAbility(std::unique_ptr<StaticAbility> sa) {
    if (sa) {
        activeAbilities_.push_back(std::move(sa));
    }
}

void StaticAbilityHandler::unregisterStaticAbility(StaticAbility* sa) {
    for (auto it = activeAbilities_.begin(); it != activeAbilities_.end(); ++it) {
        if (it->get() == sa) {
            activeAbilities_.erase(it);
            return;
        }
    }
}

void StaticAbilityHandler::applyToCard(Card* card) {
    if (!card || !game_) return;

    for (auto& ability : activeAbilities_) {
        if (!ability->appliesTo(card)) continue;

        switch (ability->getType()) {
        case StaticAbilityType::AddKeyword: {
            std::string keyword = ability->getParam("AddKeyword");
            if (keyword.empty()) continue;

            bool isTemp = (ability->getDuration() == EffectDuration::UntilEndOfTurn ||
                           ability->getDuration() == EffectDuration::ThisPhase ||
                           ability->getDuration() == EffectDuration::UntilYourNextTurn ||
                           ability->getDuration() == EffectDuration::UntilEndOfCombat);

            if (isTemp) {
                game_->getAction().addTempKeyword(card, keyword);
            } else {
                card->getCurrentState().addKeyword(keyword);
            }
            break;
        }
        case StaticAbilityType::ModifyPowerToughness: {
            int power = ability->getIntParam("NumPower", 0);
            int toughness = ability->getIntParam("NumToughness", 0);
            if (power == 0 && toughness == 0) break;

            bool isTemp = (ability->getDuration() == EffectDuration::UntilEndOfTurn ||
                           ability->getDuration() == EffectDuration::ThisPhase ||
                           ability->getDuration() == EffectDuration::UntilYourNextTurn ||
                           ability->getDuration() == EffectDuration::UntilEndOfCombat);

            if (isTemp) {
                game_->getAction().addTempPTBoost(card, power, toughness);
            } else {
                card->addPTBoost(power, toughness);
            }
            break;
        }
        default:
            // Other static ability types: future implementation
            break;
        }
    }
}

void StaticAbilityHandler::reset() {
    clearActiveAbilities();
}

void StaticAbilityHandler::clearActiveAbilities() {
    activeAbilities_.clear();
}

void StaticAbilityHandler::cleanByDuration(EffectDuration duration) {
    std::vector<Card*> effectCardsToRemove;
    activeAbilities_.erase(
        std::remove_if(activeAbilities_.begin(), activeAbilities_.end(),
            [duration, &effectCardsToRemove](const std::unique_ptr<StaticAbility>& sa) {
                if (sa->getDuration() == duration) {
                    if (auto* ec = sa->getEffectCard()) {
                        effectCardsToRemove.push_back(ec);
                    }
                    return true;
                }
                return false;
            }),
        activeAbilities_.end());

    // Remove associated effect cards from Command zone
    for (auto* ec : effectCardsToRemove) {
        if (ec && ec->getZone()) {
            ec->getZone()->remove(ec);
            ec->setZone(nullptr);
        }
    }
}

std::string StaticAbilityHandler::toString() const {
    std::string result = "StaticAbilityHandler:";
    result += "\n  Active: " + std::to_string(activeAbilities_.size());
    return result;
}

} // namespace forge
