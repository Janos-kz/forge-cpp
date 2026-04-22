#include "game/replacement/ReplacementEffect.h"
#include "game/Card.h"

namespace forge {

int ReplacementEffect::nextId_ = 0;

std::string ReplacementEffect::getParam(const std::string& key) const {
    auto it = params_.find(key);
    return (it != params_.end()) ? it->second : "";
}

std::string ReplacementEffect::getParam(const std::string& key, const std::string& defaultVal) const {
    auto it = params_.find(key);
    return (it != params_.end()) ? it->second : defaultVal;
}

int ReplacementEffect::getIntParam(const std::string& key, int defaultVal) const {
    auto it = params_.find(key);
    if (it == params_.end()) return defaultVal;
    try { return std::stoi(it->second); }
    catch (...) { return defaultVal; }
}

bool ReplacementEffect::hasParam(const std::string& key) const {
    return params_.count(key) > 0;
}

bool ReplacementEffect::zonesCheck(ZoneType hostZone) const {
    if (validHostZones_.empty()) return true;
    return validHostZones_.count(hostZone) > 0;
}

bool ReplacementEffect::canApply(const RunParams& runParams) const {
    if (suppressed_ || !active_) return false;

    // Check origin/destination zones if specified
    if (hasParam("Origin")) {
        auto it = runParams.find(AbilityKey::Origin);
        if (it == runParams.end()) return false;
        // Future: compare zone types
    }

    if (hasParam("Destination")) {
        auto it = runParams.find(AbilityKey::Destination);
        if (it == runParams.end()) return false;
        // Future: compare zone types
    }

    // Check card filters if specified
    if (hasParam("ValidCard")) {
        auto it = runParams.find(AbilityKey::Card);
        if (it == runParams.end()) return false;
        // Future: apply card filter
    }

    return true;
}

ReplacementResult ReplacementEffect::apply(RunParams& /*runParams*/) const {
    // If this replacement has params indicating a replacement, apply it
    if (hasParam("ReplaceWith")) {
        return ReplacementResult::Replaced;
    }

    if (hasParam("UpdateDescription")) {
        return ReplacementResult::Updated;
    }

    // If an overriding ability is set, the replacement has an effect to execute
    if (overridingAbility_) {
        return ReplacementResult::Replaced;
    }

    return ReplacementResult::NotReplaced;
}

std::string ReplacementEffect::toString() const {
    std::string result = "Replacement#" + std::to_string(id_);
    result += " ";
    result += replacementTypeToString(type_);
    if (hostCard_) {
        result += " on " + hostCard_->getName();
    }
    return result;
}

} // namespace forge
