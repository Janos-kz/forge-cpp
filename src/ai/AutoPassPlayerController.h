#pragma once

#include "game/PlayerController.h"

namespace forge {

class Player;
class Game;
class SpellAbility;
class TargetChoices;

// Auto-pass controller: always passes priority, makes no decisions
// Used for testing and as a base for simple AI
class AutoPassPlayerController : public PlayerController {
public:
    bool isAI() const override { return true; }

    std::vector<SpellAbility*> chooseSpellAbilityToPlay(
        Player* player, Game* game) override;

    void chooseTargets(TargetChoices& targets, SpellAbility* sa) override;
    int chooseNumber(const std::string& prompt, int min, int max) override;
    bool chooseBoolean(const std::string& prompt) override;
    void declareAttackers(Player* player, Combat* combat, Game* game) override;
    void declareBlockers(Player* player, Combat* combat, Game* game) override;
};

} // namespace forge
