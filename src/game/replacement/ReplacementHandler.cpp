#include "game/replacement/ReplacementHandler.h"
#include "game/Game.h"

namespace forge {

ReplacementHandler::ReplacementHandler(Game* game)
    : game_(game) {}

ReplacementResult ReplacementHandler::run(ReplacementType type, RunParams runParams) {
    if (isSuppressed(type)) {
        return ReplacementResult::NotReplaced;
    }

    ReplacementResult result = ReplacementResult::NotReplaced;

    for (auto& effect : activeEffects_) {
        if (!effect) continue;
        if (effect->getReplacementType() == type && effect->isActive() && effect->canApply(runParams)) {
            ReplacementResult r = effect->apply(runParams);
            if (r == ReplacementResult::Replaced) {
                return ReplacementResult::Replaced;
            }
            if (r == ReplacementResult::Updated) {
                result = ReplacementResult::Updated;
            }
        }
    }

    return result;
}

bool ReplacementHandler::canApplyEffect(const ReplacementEffect* effect, ReplacementType type, const RunParams& runParams) const {
    if (!effect) return false;
    if (effect->getReplacementType() != type) return false;
    if (!effect->isActive()) return false;
    if (!effect->canApply(runParams)) return false;
    return true;
}

void ReplacementHandler::registerReplacementEffect(std::unique_ptr<ReplacementEffect> effect) {
    if (effect) {
        activeEffects_.push_back(std::move(effect));
    }
}

void ReplacementHandler::unregisterReplacementEffect(ReplacementEffect* effect) {
    for (auto it = activeEffects_.begin(); it != activeEffects_.end(); ++it) {
        if (it->get() == effect) {
            activeEffects_.erase(it);
            return;
        }
    }
}

void ReplacementHandler::suppressMode(ReplacementType mode) {
    suppressedModes_.insert(mode);
}

void ReplacementHandler::clearSuppression(ReplacementType mode) {
    suppressedModes_.erase(mode);
}

bool ReplacementHandler::isSuppressed(ReplacementType mode) const {
    return suppressedModes_.count(mode) > 0;
}

void ReplacementHandler::reset() {
    clearActiveEffects();
    suppressedModes_.clear();
}

void ReplacementHandler::clearActiveEffects() {
    activeEffects_.clear();
}

std::string ReplacementHandler::toString() const {
    std::string result = "ReplacementHandler:";
    result += "\n  Active: " + std::to_string(activeEffects_.size());
    result += "\n  Suppressed: " + std::to_string(suppressedModes_.size());
    return result;
}

} // namespace forge
