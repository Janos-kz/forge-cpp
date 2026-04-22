#pragma once

#include "game/ability/ApiType.h"
#include "game/ability/SpellAbilityEffect.h"

#include <unordered_map>
#include <memory>

namespace forge {

// EffectRegistry: maps ApiType to SpellAbilityEffect instances
// Implements the Strategy pattern with static dispatch
// Maps to the implicit registry in forge.game.ability.ApiType (enum)
//
// Each ApiType maps to a singleton SpellAbilityEffect instance.
// Effects are stateless — SpellAbility carries all mutable state.
class EffectRegistry {
public:
    // Get the singleton effect for a given ApiType
    // Returns nullptr if no effect is registered for that type
    static SpellAbilityEffect* getEffect(ApiType api);

    // Check if an effect is registered for a given ApiType
    static bool hasEffect(ApiType api);

    // Get the number of registered effects
    static int size();

private:
    static std::unordered_map<ApiType, std::unique_ptr<SpellAbilityEffect>> effects_;
    static bool initialized_;
    static void initialize();
};

} // namespace forge
