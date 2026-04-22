#pragma once

#include "game/ability/ApiType.h"

#include <string>

namespace forge {

class SpellAbility;

// SpellAbilityEffect: abstract base class for all game effects
// Maps to forge.game.ability.SpellAbilityEffect
//
// Each effect implements resolve() to perform the actual game logic.
// Effects are stateless singletons — SpellAbility carries all mutable state.
class SpellAbilityEffect {
public:
    virtual ~SpellAbilityEffect() = default;

    // Resolve this effect (the core method)
    virtual void resolve(SpellAbility* sa) = 0;

    // Get the stack description for this effect
    virtual std::string getStackDescription(SpellAbility* sa) const;

    // Get the ApiType this effect handles
    virtual ApiType getApiType() const = 0;

protected:
    // Helper: get integer param with fallback
    static int getIntParam(const SpellAbility* sa, const std::string& key, int defaultVal = 0);
};

} // namespace forge
