#include "ai/AutoPassPlayerController.h"
#include "game/Player.h"
#include "game/Game.h"
#include "game/Combat.h"
#include "game/spellability/SpellAbility.h"
#include "game/spellability/TargetChoices.h"

namespace forge {

std::vector<SpellAbility*> AutoPassPlayerController::chooseSpellAbilityToPlay(
    Player* player, Game* game) {
    // Always pass priority
    (void)player;
    (void)game;
    return {};
}

void AutoPassPlayerController::chooseTargets(TargetChoices& targets, SpellAbility* sa) {
    // No-op: auto-pass doesn't choose targets
    (void)targets;
    (void)sa;
}

int AutoPassPlayerController::chooseNumber(const std::string& prompt, int min, int max) {
    // Return minimum
    (void)prompt;
    (void)max;
    return min;
}

bool AutoPassPlayerController::chooseBoolean(const std::string& prompt) {
    // Default to no
    (void)prompt;
    return false;
}

void AutoPassPlayerController::declareAttackers(Player* player, Combat* combat, Game* game) {
    // Auto-pass attacks with nothing
    (void)player; (void)combat; (void)game;
}

void AutoPassPlayerController::declareBlockers(Player* player, Combat* combat, Game* game) {
    // Auto-pass blocks with nothing
    (void)player; (void)combat; (void)game;
}

} // namespace forge
