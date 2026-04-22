#include "game/spellability/SpellAbilityStackInstance.h"
#include "game/Card.h"
#include "game/Player.h"

namespace forge {

int SpellAbilityStackInstance::nextId_ = 0;

SpellAbilityStackInstance::SpellAbilityStackInstance(std::unique_ptr<SpellAbility> sa)
    : ability_(std::move(sa)) {
    id_ = ++nextId_;
}

Card* SpellAbilityStackInstance::getSourceCard() const {
    return ability_ ? ability_->getHostCard() : nullptr;
}

Player* SpellAbilityStackInstance::getActivatingPlayer() const {
    return ability_ ? ability_->getActivatingPlayer() : nullptr;
}

TargetChoices& SpellAbilityStackInstance::getTargetChoices() {
    static TargetChoices empty;
    return ability_ ? ability_->getTargets() : empty;
}

const TargetChoices& SpellAbilityStackInstance::getTargetChoices() const {
    static const TargetChoices empty;
    return ability_ ? ability_->getTargets() : empty;
}

bool SpellAbilityStackInstance::isSpell() const {
    return ability_ && ability_->isSpell();
}

bool SpellAbilityStackInstance::isAbility() const {
    return ability_ && ability_->isAbility();
}

bool SpellAbilityStackInstance::isTrigger() const {
    return ability_ && ability_->isTrigger();
}

bool SpellAbilityStackInstance::isOptionalTrigger() const {
    return ability_ && ability_->isOptionalTrigger();
}

std::string SpellAbilityStackInstance::toString() const {
    std::string result = "Stack#" + std::to_string(id_);
    if (stackDescription_.empty() && ability_) {
        result += " " + ability_->toString();
    } else {
        result += " " + stackDescription_;
    }
    return result;
}

} // namespace forge
