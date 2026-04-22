#pragma once

#include "game/replacement/ReplacementEffect.h"
#include "game/replacement/ReplacementType.h"
#include "game/ability/AbilityKey.h"

#include <vector>
#include <memory>
#include <set>

namespace forge {

class Game;
class Card;
class Player;

// ReplacementHandler: central orchestrator for replacement effects
// Maps to forge.game.replacement.ReplacementHandler
//
// When a game event is about to happen (e.g., a creature would die),
// the ReplacementHandler checks all active replacement effects to see
// if any of them apply. If so, the event is replaced/modified.
class ReplacementHandler {
public:
    explicit ReplacementHandler(Game* game);
    ~ReplacementHandler() = default;

    // Run replacement effects for a given event type
    // Returns the final ReplacementResult after all applicable effects are processed
    ReplacementResult run(ReplacementType type, RunParams runParams);

    // Registration
    void registerReplacementEffect(std::unique_ptr<ReplacementEffect> effect);
    void unregisterReplacementEffect(ReplacementEffect* effect);

    // Suppression
    void suppressMode(ReplacementType mode);
    void clearSuppression(ReplacementType mode);
    bool isSuppressed(ReplacementType mode) const;

    // Active effects
    const std::vector<std::unique_ptr<ReplacementEffect>>& getActiveEffects() const { return activeEffects_; }

    // Reset
    void reset();
    void clearActiveEffects();

    // Debug
    std::string toString() const;

private:
    bool canApplyEffect(const ReplacementEffect* effect, ReplacementType type, const RunParams& runParams) const;

    Game* game_;
    std::vector<std::unique_ptr<ReplacementEffect>> activeEffects_;
    std::set<ReplacementType> suppressedModes_;
};

} // namespace forge
