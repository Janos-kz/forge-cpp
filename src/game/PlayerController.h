#pragma once

#include <vector>
#include <string>

namespace forge {

// Forward declarations
class Game;
class Player;
class SpellAbility;
class TargetChoices;
class Combat;

// Base class for player controllers (AI/Human)
// Maps to forge.game.player.PlayerController
//
// The game engine calls these methods to request player decisions.
// Human implementations will defer and call back later (async).
// AI implementations compute synchronously and return immediately.
class PlayerController {
public:
    virtual ~PlayerController() = default;
    virtual bool isAI() const { return false; }

    // Priority response: return SAs to play, or empty vector to pass priority
    // Called when the player receives priority during a game step
    virtual std::vector<SpellAbility*> chooseSpellAbilityToPlay(
        Player* player, Game* game) = 0;

    // Choose targets for a spell/ability (fill in the TargetChoices)
    virtual void chooseTargets(TargetChoices& targets, SpellAbility* sa) = 0;

    // Choose a number (for X cost, scry, etc.)
    virtual int chooseNumber(const std::string& prompt, int min, int max) = 0;

    // Choose yes/no (for optional triggers, scry bottom, etc.)
    virtual bool chooseBoolean(const std::string& prompt) = 0;

    // Combat: declare which creatures attack (populate Combat object)
    virtual void declareAttackers(Player* player, Combat* combat, Game* game) = 0;

    // Combat: declare which creatures block (populate Combat object)
    virtual void declareBlockers(Player* player, Combat* combat, Game* game) = 0;
};

} // namespace forge
