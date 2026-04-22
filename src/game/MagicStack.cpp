#include "game/MagicStack.h"
#include "game/Game.h"
#include "game/action/GameAction.h"
#include "game/ability/EffectRegistry.h"

namespace forge {

MagicStack::MagicStack(Game* game)
    : game_(game) {}

void MagicStack::add(std::unique_ptr<SpellAbilityStackInstance> si) {
    if (frozen_) {
        // Future: add to frozenStack
        return;
    }
    stack_.push_back(std::move(si));
}

SpellAbilityStackInstance* MagicStack::peek() const {
    if (stack_.empty()) return nullptr;
    return stack_.back().get();
}

std::unique_ptr<SpellAbilityStackInstance> MagicStack::pop() {
    if (stack_.empty()) return nullptr;
    auto top = std::move(stack_.back());
    stack_.pop_back();
    return top;
}

void MagicStack::remove(SpellAbilityStackInstance* si) {
    for (auto it = stack_.begin(); it != stack_.end(); ++it) {
        if (it->get() == si) {
            stack_.erase(it);
            return;
        }
    }
}

void MagicStack::clear() {
    stack_.clear();
}

void MagicStack::freeze() {
    frozen_ = true;
}

void MagicStack::unfreeze() {
    frozen_ = false;
}

void MagicStack::resolveStack() {
    if (isEmpty() || resolving_) return;

    resolving_ = true;
    freeze();

    while (!isEmpty()) {
        resolveTop();
    }

    unfreeze();
    resolving_ = false;
}

bool MagicStack::resolveTop() {
    if (isEmpty()) return false;

    auto si = pop();
    if (!si) return false;

    SpellAbility* sa = si->getSpellAbility();
    if (!sa) return true;

    // Check if targets are still valid (fizzle check)
    bool fizzled = false;
    if (sa->usesTargeting() && sa->getTargets().hasTargets()) {
        if (!sa->getTargets().hasLegalTargets()) {
            // Spell fizzles — move to graveyard without resolving
            fizzled = true;
            if (sa->isSpell() && sa->getHostCard()) {
                Card* host = sa->getHostCard();
                if (host->getZone() == game_->getStackZone()) {
                    game_->getAction().moveToGraveyard(host, sa);
                }
            }
        }
    }

    if (!fizzled) {
        // Resolve via effect system
        ApiType api = sa->getApi();
        if (EffectRegistry::hasEffect(api)) {
            EffectRegistry::getEffect(api)->resolve(sa);
        }

        // Move non-permanent spells to graveyard after resolving
        if (sa->isSpell() && sa->getHostCard()) {
            Card* host = sa->getHostCard();
            if (host->getZone() == game_->getStackZone()) {
                game_->getAction().moveToGraveyard(host, sa);
            }
        }
    }

    return true;
}

void MagicStack::addSpellCastThisTurn(SpellAbility* sa) {
    if (sa) {
        spellsCastThisTurn_.push_back(sa);
    }
}

void MagicStack::onNextTurn() {
    spellsCastLastTurn_ = std::move(spellsCastThisTurn_);
    spellsCastThisTurn_.clear();
}

std::string MagicStack::toString() const {
    std::string result = "Stack (" + std::to_string(size()) + "):";
    for (const auto& si : stack_) {
        result += "\n  " + si->toString();
    }
    return result;
}

} // namespace forge
