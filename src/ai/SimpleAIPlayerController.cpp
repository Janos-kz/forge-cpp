#include "ai/SimpleAIPlayerController.h"
#include "game/Player.h"
#include "game/Game.h"
#include "game/Combat.h"
#include "game/Card.h"
#include "game/PhaseType.h"
#include "game/spellability/SpellAbility.h"
#include "game/spellability/TargetChoices.h"
#include "game/spellability/Cost.h"
#include "game/ManaPool.h"
#include "game/MagicStack.h"

#include <algorithm>

namespace forge {

// ============================================================================
// Helper: check if an attacker can be profitably sent
// ============================================================================

static bool canProfitablyAttack(Card* attacker, const std::vector<Card*>& oppCreatures) {
    if (oppCreatures.empty()) return true; // no defenders — always attack

    int power = attacker->getNetPower();
    bool hasEvasion = attacker->getCurrentState().hasKeyword("Flying") ||
                       attacker->getCurrentState().hasKeyword("Menace") ||
                       attacker->getCurrentState().hasKeyword("Shadow");

    if (hasEvasion) return true; // evasion — likely gets through

    // Check if any opponent creature can kill this attacker
    for (auto* opp : oppCreatures) {
        if (!opp || opp->isTapped() || opp->isPhasedOut()) continue;
        if (opp->getNetPower() >= attacker->getNetToughness()) {
            // Opponent can kill our attacker — don't attack
            return false;
        }
    }
    return true;
}

// ============================================================================
// Spell selection
// ============================================================================

std::vector<SpellAbility*> SimpleAIPlayerController::chooseSpellAbilityToPlay(
    Player* player, Game* game) {
    std::vector<SpellAbility*> result;

    if (!player || !game) return result;

    Player* opponent = game->getNextPlayerAfter(player);
    auto* hand = player->getHand();
    if (!hand) return result;

    // P9C.1: Land drops first
    if (player->getLandsPlayedThisTurn() < 1) {
        for (auto* card : hand->getCards()) {
            if (!card || !card->getCurrentState().getType().isLand()) continue;
            for (auto& sa : card->getSpellAbilities()) {
                if (!sa) continue;
                if (sa->isLandAbility() && sa->canCastTiming(player)) {
                    result.push_back(sa.get());
                    return result; // play land, done for now
                }
            }
        }
    }

    // P9C.3+P9C.4: Scan hand for all playable SAs
    for (auto* card : hand->getCards()) {
        if (!card || !card->getGame()) continue;

        bool isLand = card->getCurrentState().getType().isLand();
        for (auto& sa : card->getSpellAbilities()) {
            if (!sa) continue;
            if (sa->isLandAbility()) continue; // handled above

            // P9C.4: Let canCastTiming handle instant vs sorcery
            // But still prefer main phases for non-instant spells
            bool isMainPhase = game->getPhase() == PhaseType::Main1 ||
                               game->getPhase() == PhaseType::Main2;
            if (!sa->canCastTiming(player)) continue;
            if (sa->isSorcerySpeed() && !isMainPhase) continue;

            if (!sa->getPayCosts().canPay(player, sa.get())) continue;

            // P9C.2: Don't skip targeted spells — let chooseTargets handle it
            result.push_back(sa.get());
        }
    }

    if (!result.empty()) {
        // P9C.3: Sort by priority — play all affordable spells
        // Engine processes one at a time via priority, so returning all lets us chain casts
        // For now, return the first one (engine will re-ask each priority pass)
        // Just return the first valid to avoid complex ordering for now
        std::vector<SpellAbility*> first = {result[0]};
        return first;
    }

    return result; // empty = pass
}

// ============================================================================
// Targeting
// ============================================================================

void SimpleAIPlayerController::chooseTargets(TargetChoices& targets, SpellAbility* sa) {
    if (!sa || !sa->getHostCard()) return;

    auto* game = sa->getHostCard()->getGame();
    auto* player = sa->getActivatingPlayer();
    if (!game || !player) return;

    Player* opponent = game->getNextPlayerAfter(player);
    auto* oppBF = opponent ? opponent->getBattlefield() : nullptr;
    auto* ownBF = player->getBattlefield();

    // Determine target type from SA params
    std::string validTgts = sa->getParam("ValidTgts");
    ApiType api = sa->getApi();
    bool targetIsCard = sa->getTargets().isTargetingCard();

    if (!targetIsCard) {
        // Player-targeting spell: target the opponent
        if (opponent && opponent->isInGame()) {
            targets.addTargetPlayer(opponent);
        }
        return;
    }

    // Card-targeting spells: choose based on effect type
    // Damage/Destroy/Exile → opponent's strongest creature
    // Pump/Buff → own weakest creature

    bool targetOpponent = (api == ApiType::DealDamage || api == ApiType::Destroy ||
                          api == ApiType::Exile || api == ApiType::Sacrifice);

    if (targetOpponent && oppBF) {
        auto oppCards = oppBF->getCards();
        // Filter to creatures
        std::vector<Card*> oppCreatures;
        for (auto* c : oppCards) {
            if (c && c->getCurrentState().getType().isCreature() && !c->isPhasedOut()) {
                oppCreatures.push_back(c);
            }
        }

        if (!oppCreatures.empty()) {
            // Target strongest creature (highest power, then toughness)
            std::sort(oppCreatures.begin(), oppCreatures.end(),
                [](Card* a, Card* b) {
                    if (a->getNetPower() != b->getNetPower())
                        return a->getNetPower() > b->getNetPower();
                    return a->getNetToughness() > b->getNetToughness();
                });
            targets.addTargetCard(oppCreatures[0]);
            return;
        }
    }

    // Target own creatures (pump/buff)
    if (ownBF) {
        auto ownCards = ownBF->getCards();
        std::vector<Card*> ownCreatures;
        for (auto* c : ownCards) {
            if (c && c->getCurrentState().getType().isCreature() && !c->isPhasedOut()) {
                ownCreatures.push_back(c);
            }
        }

        if (!ownCreatures.empty()) {
            // Target weakest creature (maximize value of buffs)
            std::sort(ownCreatures.begin(), ownCreatures.end(),
                [](Card* a, Card* b) {
                    if (a->getNetPower() != b->getNetPower())
                        return a->getNetPower() < b->getNetPower();
                    return a->getNetToughness() < b->getNetToughness();
                });
            targets.addTargetCard(ownCreatures[0]);
            return;
        }
    }
}

// ============================================================================
// Number/Boolean choices
// ============================================================================

int SimpleAIPlayerController::chooseNumber(const std::string& prompt, int min, int max) {
    // P9C.8: Context-aware X choices
    std::string lower = prompt;
    for (auto& c : lower) c = tolower(c);

    if (lower.find("x") != std::string::npos ||
        lower.find("damageamount") != std::string::npos ||
        lower.find("choose x") != std::string::npos) {
        return max; // aggressive X
    }
    // Default: max (same as before)
    return max;
}

bool SimpleAIPlayerController::chooseBoolean(const std::string& prompt) {
    // P9C.7: Context-aware boolean choices
    std::string lower = prompt;
    for (auto& c : lower) c = tolower(c);

    if (lower.find("mulligan") != std::string::npos) {
        return false; // always keep hand
    }
    // Default: false (conservative)
    return false;
}

// ============================================================================
// Combat declaration
// ============================================================================

void SimpleAIPlayerController::declareAttackers(Player* player, Combat* combat, Game* game) {
    if (!combat || !player || !game) return;

    auto* bf = player->getBattlefield();
    if (!bf) return;

    Player* defender = game->getNextPlayerAfter(player);
    if (!defender) return;

    // Get opponent's untapped creatures for attack evaluation
    auto* oppBF = defender->getBattlefield();
    std::vector<Card*> oppCreatures;
    if (oppBF) {
        for (auto* c : oppBF->getCards()) {
            if (c && c->getCurrentState().getType().isCreature() &&
                !c->isTapped() && !c->isPhasedOut()) {
                oppCreatures.push_back(c);
            }
        }
    }

    for (auto* card : bf->getCards()) {
        if (!card) continue;
        if (!card->getCurrentState().getType().isCreature()) continue;
        if (card->isTapped()) continue;
        if (card->isSick()) continue;

        // P9C.5: Only attack if profitable
        if (!canProfitablyAttack(card, oppCreatures)) continue;

        combat->addAttacker(card, defender);

        // Tap unless has vigilance
        if (!card->getCurrentState().hasKeyword("Vigilance")) {
            card->setTapped(true);
        }
    }
}

void SimpleAIPlayerController::declareBlockers(Player* player, Combat* combat, Game* game) {
    (void)game;
    if (!combat || !player) return;

    // Get unblocked attackers sorted by power descending
    auto unblocked = combat->getUnblockedAttackers();
    if (unblocked.empty()) return;

    std::sort(unblocked.begin(), unblocked.end(),
        [](Card* a, Card* b) { return a->getNetPower() > b->getNetPower(); });

    // Get available blockers (untapped creatures)
    auto* bf = player->getBattlefield();
    if (!bf) return;

    std::vector<Card*> available;
    for (auto* card : bf->getCards()) {
        if (card && card->getCurrentState().getType().isCreature() && !card->isTapped()) {
            available.push_back(card);
        }
    }

    // P9C.6: Smart blocking
    for (auto* attacker : unblocked) {
        if (available.empty()) break;

        int atkPower = attacker->getNetPower();
        if (atkPower <= 0) continue; // no damage to prevent

        bool hasDeathtouch = attacker->getCurrentState().hasKeyword("Deathtouch");
        bool hasFirstStrike = attacker->getCurrentState().hasKeyword("First Strike");
        bool hasTrample = attacker->getCurrentState().hasKeyword("Trample");

        // Skip blocking if attacker has First Strike and we have no FS blockers
        if (hasFirstStrike && !hasDeathtouch) {
            bool hasFSBlocker = false;
            for (auto* blk : available) {
                if (blk->getCurrentState().hasKeyword("First Strike")) {
                    hasFSBlocker = true;
                    break;
                }
            }
            if (!hasFSBlocker) continue; // FS kills our blocker before it deals damage
        }

        // Find best blocker
        int bestIdx = -1;
        int bestScore = -1;

        for (int i = 0; i < static_cast<int>(available.size()); i++) {
            auto* blk = available[i];
            int blkPow = blk->getNetPower();
            int blkTgh = blk->getNetToughness();

            // With deathtouch, any blocker works
            if (hasDeathtouch) {
                // Prefer weakest blocker
                int score = 1000 - blkTgh;
                if (score > bestScore) { bestScore = score; bestIdx = i; }
                continue;
            }

            // Prefer blocker that survives
            bool survives = (blkTgh > atkPower);
            int score = survives ? (1000 + blkTgh) : (100 + blkTgh);

            // Penalty for losing our blocker
            if (!survives) {
                score -= atkPower * 10; // heavy penalty for losing big blockers
            }

            if (score > bestScore) { bestScore = score; bestIdx = i; }
        }

        // Don't block if the trade is too unfavorable
        if (bestIdx >= 0) {
            auto* blocker = available[bestIdx];
            int blkTgh = blocker->getNetToughness();
            bool survives = blkTgh > atkPower;

            // Skip if blocker dies and attacker is weak (unfavorable trade)
            if (!survives && !hasDeathtouch && atkPower <= 1) continue;

            // Skip if blocker dies and we'd lose something big
            if (!survives && blkTgh >= 4 && atkPower <= 2) continue;

            combat->addBlocker(attacker, blocker);
            available.erase(available.begin() + bestIdx);

            // P9C.6: Don't tap blockers — blocking doesn't cause tapping
        }
    }
}

} // namespace forge
