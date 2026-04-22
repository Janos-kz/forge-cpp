#include "game/spellability/SpellAbility.h"
#include "game/Card.h"
#include "game/Player.h"
#include "game/Game.h"
#include "game/GameEnums.h"
#include "game/PhaseType.h"

namespace forge {

GameEntityView* SpellAbility::getView() {
    return nullptr; // placeholder
}

std::string SpellAbility::getParam(const std::string& key) const {
    auto it = params_.find(key);
    return (it != params_.end()) ? it->second : "";
}

std::string SpellAbility::getParam(const std::string& key, const std::string& defaultVal) const {
    auto it = params_.find(key);
    return (it != params_.end()) ? it->second : defaultVal;
}

int SpellAbility::getIntParam(const std::string& key, int defaultVal) const {
    auto it = params_.find(key);
    if (it == params_.end()) return defaultVal;
    try { return std::stoi(it->second); }
    catch (...) { return defaultVal; }
}

bool SpellAbility::hasParam(const std::string& key) const {
    return params_.count(key) > 0;
}

std::string SpellAbility::getSVar(const std::string& key) const {
    auto it = svars_.find(key);
    return (it != svars_.end()) ? it->second : "";
}

bool SpellAbility::canCastTiming(Player* player) const {
    // Non-sorcery speed: instant timing — always allowed
    if (!sorcerySpeed_) return true;

    // Mana abilities can be activated any time
    if (isManaAbility()) return true;

    // Must be in Play stage and have valid game/player
    if (!player || !player->getGame()) return false;
    auto* game = player->getGame();
    if (game->getStage() != GameStage::Play) return false;

    // Must be the active player and during their turn
    if (game->getActivePlayer() != player) return false;
    if (game->getPhaseHandler().getPlayerTurn() != player) return false;

    // Must be in a main phase
    PhaseType phase = game->getPhase();
    return phase == PhaseType::Main1 || phase == PhaseType::Main2;
}

std::unique_ptr<SpellAbility> SpellAbility::clone() const {
    auto copy = std::make_unique<SpellAbility>();
    copy->game_ = game_;
    copy->id_ = id_;
    copy->hostCard_ = hostCard_;
    copy->api_ = api_;
    copy->saType_ = saType_;
    copy->payCosts_ = payCosts_;
    copy->activatingPlayer_ = activatingPlayer_;
    copy->description_ = description_;
    copy->stackDescription_ = stackDescription_;
    copy->targetChoices_ = targetChoices_;
    copy->usesTargeting_ = usesTargeting_;
    copy->params_ = params_;
    copy->svars_ = svars_;
    copy->isManaAbility_ = isManaAbility_;
    copy->optionalTrigger_ = optionalTrigger_;
    copy->copied_ = copied_;
    copy->sorcerySpeed_ = sorcerySpeed_;
    copy->altCost_ = altCost_;
    if (subAbility_) {
        copy->subAbility_ = subAbility_->clone();
    }
    return copy;
}

std::string SpellAbility::toString() const {
    std::string result = saTypeToString(saType_);
    result += std::string(" [") + apiTypeToString(api_) + "]";
    if (hostCard_) {
        result += " from " + hostCard_->getName();
    }
    if (activatingPlayer_) {
        result += " by " + activatingPlayer_->getName();
    }
    if (usesTargeting_) {
        result += " " + targetChoices_.toString();
    }
    if (!description_.empty()) {
        result += " \"" + description_ + "\"";
    }
    return result;
}

} // namespace forge
