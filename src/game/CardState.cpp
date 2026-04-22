#include "game/CardState.h"
#include "game/Card.h"

namespace forge {

CardState::CardState(Card* card, CardStateName name)
    : card_(card), stateName_(name) {}

bool CardState::hasKeyword(const std::string& kw) const {
    for (const auto& k : keywords_) {
        if (k == kw) return true;
    }
    return false;
}

std::string CardState::getSVar(const std::string& name) const {
    auto it = svars_.find(name);
    return (it != svars_.end()) ? it->second : "";
}

bool CardState::hasSVar(const std::string& name) const {
    return svars_.count(name) > 0;
}

void CardState::copyFrom(const CardState& source) {
    name_ = source.name_;
    type_ = source.type_;
    manaCost_ = source.manaCost_;
    color_ = source.color_;
    oracleText_ = source.oracleText_;
    flavorName_ = source.flavorName_;
    basePower_ = source.basePower_;
    baseToughness_ = source.baseToughness_;
    basePowerString_ = source.basePowerString_;
    baseToughnessString_ = source.baseToughnessString_;
    baseLoyalty_ = source.baseLoyalty_;
    baseDefense_ = source.baseDefense_;
    keywords_ = source.keywords_;
    abilities_ = source.abilities_;
    triggers_ = source.triggers_;
    staticAbilities_ = source.staticAbilities_;
    replacements_ = source.replacements_;
    svars_ = source.svars_;
    imageKey_ = source.imageKey_;
    rarity_ = source.rarity_;
    setCode_ = source.setCode_;
}

std::string CardState::toString() const {
    std::string result = name_;
    if (!manaCost_.isEmpty()) {
        result += " " + manaCost_.toString();
    }
    result += " " + type_.toString();
    if (hasPT()) {
        result += " " + basePowerString_ + "/" + baseToughnessString_;
    }
    if (!oracleText_.empty()) {
        result += "\n  " + oracleText_;
    }
    return result;
}

} // namespace forge
