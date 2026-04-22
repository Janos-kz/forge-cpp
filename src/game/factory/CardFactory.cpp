#include "game/factory/CardFactory.h"
#include "game/factory/AbilityFactory.h"
#include "game/factory/TriggerFactory.h"
#include "game/factory/ReplacementFactory.h"
#include "game/factory/StaticFactory.h"
#include "game/Card.h"
#include "game/CardState.h"
#include "game/Game.h"

namespace forge {

namespace CardFactory {

void buildAbilities(Card* card) {
    if (!card) return;

    // Iterate over all card states and build abilities for each
    for (const auto& [name, state] : card->getStates()) {
        if (!state) continue;

        // Get SVars from this state
        const auto& svars = state->getSVars();

        // Build SpellAbilities from raw ability strings
        for (const auto& abStr : state->getAbilities()) {
            if (abStr.empty()) continue;
            auto sa = AbilityFactory::buildAbility(abStr, card, svars);
            if (sa) {
                card->addSpellAbility(std::move(sa));
            }
        }

        // Build Triggers from raw trigger strings
        for (const auto& trigStr : state->getTriggers()) {
            if (trigStr.empty()) continue;
            auto trigger = TriggerFactory::buildTrigger(trigStr, card, svars);
            if (trigger) {
                card->addTrigger(std::move(trigger));
            }
        }

        // Build ReplacementEffects from raw replacement strings
        for (const auto& replStr : state->getReplacementEffects()) {
            if (replStr.empty()) continue;
            auto re = ReplacementFactory::buildReplacement(replStr, card, svars);
            if (re) {
                Game* game = card->getGame();
                if (game) {
                    game->getReplacementHandler().registerReplacementEffect(std::move(re));
                }
            }
        }

        // Build StaticAbilities from raw static ability strings
        for (const auto& saStr : state->getStaticAbilities()) {
            if (saStr.empty()) continue;
            auto staticAb = StaticFactory::buildStaticAbility(saStr, card, svars);
            if (staticAb) {
                Game* game = card->getGame();
                if (game) {
                    game->getStaticAbilityHandler().registerStaticAbility(std::move(staticAb));
                }
            }
        }
    }
}

} // namespace CardFactory
} // namespace forge
