#pragma once

#include "game/PlayerController.h"

namespace forge {

class SimpleAIPlayerController : public PlayerController {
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
