#pragma once

#include "game/spellability/SpellAbilityStackInstance.h"

#include <deque>
#include <vector>
#include <memory>
#include <functional>

namespace forge {

// Forward declarations
class Game;
class SpellAbility;
class Player;

// MagicStack: the LIFO stack for spell abilities
// Maps to forge.game.zone.MagicStack
class MagicStack {
public:
    explicit MagicStack(Game* game);
    ~MagicStack() = default;

    // Stack manipulation
    void add(std::unique_ptr<SpellAbilityStackInstance> si);
    SpellAbilityStackInstance* peek() const;
    std::unique_ptr<SpellAbilityStackInstance> pop();
    void remove(SpellAbilityStackInstance* si);
    void clear();

    // Size
    int size() const { return static_cast<int>(stack_.size()); }
    bool isEmpty() const { return stack_.empty(); }

    // Resolution
    bool isResolving() const { return resolving_; }
    void setResolving(bool v) { resolving_ = v; }
    void resolveStack();  // resolve entire stack (top-down)
    bool resolveTop();     // resolve single top item (P7: step-by-step)

    // Frozen (no new entries while processing)
    bool isFrozen() const { return frozen_; }
    void freeze();
    void unfreeze();

    // Cast tracking
    void addSpellCastThisTurn(SpellAbility* sa);
    const std::vector<SpellAbility*>& getSpellsCastThisTurn() const { return spellsCastThisTurn_; }
    const std::vector<SpellAbility*>& getSpellsCastLastTurn() const { return spellsCastLastTurn_; }
    void onNextTurn(); // rotate cast lists

    // Iteration
    using StackContainer = std::deque<std::unique_ptr<SpellAbilityStackInstance>>;
    const StackContainer& getStack() const { return stack_; }

    std::string toString() const;

private:
    Game* game_;
    StackContainer stack_;
    bool resolving_ = false;
    bool frozen_ = false;
    std::vector<SpellAbility*> spellsCastThisTurn_;
    std::vector<SpellAbility*> spellsCastLastTurn_;
};

} // namespace forge
