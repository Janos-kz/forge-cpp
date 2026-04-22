#include "game/ability/EffectDraw.h"
#include "game/ability/EffectRegistry.h"
#include "game/ability/AbilityKey.h"
#include "game/spellability/SpellAbility.h"
#include "game/Card.h"
#include "game/Player.h"
#include "game/PlayerController.h"
#include "game/Game.h"
#include "game/action/GameAction.h"
#include "game/ZoneType.h"
#include "game/CounterType.h"
#include "game/Zone.h"
#include "game/ManaPool.h"
#include "game/trigger/TriggerType.h"
#include "game/staticability/StaticAbility.h"
#include "core/ManaCostShard.h"
#include "util/TextUtil.h"

#include <algorithm>
#include <random>

namespace forge {

// ============================================================
// DrawEffect
// ============================================================

void DrawEffect::resolve(SpellAbility* sa) {
    int numCards = getIntParam(sa, "NumCards", 1);
    auto* player = sa->getActivatingPlayer();
    if (player && player->getGame()) {
        player->getGame()->getAction().drawCards(player, numCards);
    }
}

// ============================================================
// GainLifeEffect
// ============================================================

void GainLifeEffect::resolve(SpellAbility* sa) {
    int amount = getIntParam(sa, "LifeAmount", 1);
    auto* player = sa->getActivatingPlayer();
    if (player) {
        player->gainLife(amount);
    }
}

// ============================================================
// LoseLifeEffect
// ============================================================

void LoseLifeEffect::resolve(SpellAbility* sa) {
    int amount = getIntParam(sa, "LifeAmount", 1);
    // If targeting, lose life from target player
    const auto& targets = sa->getTargets();
    if (targets.hasTargets()) {
        for (auto* p : targets.getTargetPlayers()) {
            if (p) p->loseLife(amount);
        }
    } else if (auto* player = sa->getActivatingPlayer()) {
        player->loseLife(amount);
    }
}

// ============================================================
// DealDamageEffect
// ============================================================

void DealDamageEffect::resolve(SpellAbility* sa) {
    int dmg = getIntParam(sa, "DamageAmount", 1);
    Card* source = sa->getHostCard();
    auto* game = source ? source->getGame() : nullptr;
    if (!game) return;

    const auto& targets = sa->getTargets();
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            game->getAction().dealDamage(source, card, dmg, false, sa);
        }
    }
    for (auto* player : targets.getTargetPlayers()) {
        if (player) {
            game->getAction().dealDamageToPlayer(source, player, dmg, false, sa);
        }
    }
}

std::string DealDamageEffect::getStackDescription(SpellAbility* sa) const {
    if (!sa) return "";
    int dmg = getIntParam(sa, "DamageAmount", 1);
    return std::to_string(dmg) + " damage";
}

// ============================================================
// DestroyEffect
// ============================================================

void DestroyEffect::resolve(SpellAbility* sa) {
    const auto& targets = sa->getTargets();
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (!game) return;
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            game->getAction().destroy(card, sa);
        }
    }
}

// ============================================================
// ExileEffect
// ============================================================

void ExileEffect::resolve(SpellAbility* sa) {
    const auto& targets = sa->getTargets();
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (!game) return;
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            game->getAction().exile(card, sa);
        }
    }
}

// ============================================================
// SacrificeEffect
// ============================================================

void SacrificeEffect::resolve(SpellAbility* sa) {
    const auto& targets = sa->getTargets();
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (!game) return;
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            game->getAction().sacrifice(card, sa);
        }
    }
}

// ============================================================
// DiscardEffect
// ============================================================

void DiscardEffect::resolve(SpellAbility* sa) {
    int numCards = getIntParam(sa, "NumCards", 1);
    const auto& targets = sa->getTargets();
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (targets.hasTargets()) {
        for (auto* player : targets.getTargetPlayers()) {
            if (player && game) {
                game->getAction().discard(player, numCards, sa);
            }
        }
    } else if (auto* player = sa->getActivatingPlayer()) {
        if (game) game->getAction().discard(player, numCards, sa);
    }
}

// ============================================================
// AddCounterEffect
// ============================================================

void AddCounterEffect::resolve(SpellAbility* sa) {
    int amount = getIntParam(sa, "CounterNum", 1);
    std::string counterStr = sa->getParam("CounterType", "P1P1");
    int counterType = CounterType::parseCounterType(counterStr);
    const auto& targets = sa->getTargets();
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            card->addCounter(counterType, amount);
        }
    }
}

// ============================================================
// RemoveCounterEffect
// ============================================================

void RemoveCounterEffect::resolve(SpellAbility* sa) {
    int amount = getIntParam(sa, "CounterNum", 1);
    std::string counterStr = sa->getParam("CounterType", "P1P1");
    int counterType = CounterType::parseCounterType(counterStr);
    const auto& targets = sa->getTargets();
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            card->subtractCounter(counterType, amount);
        }
    }
}

// ============================================================
// TapEffect
// ============================================================

void TapEffect::resolve(SpellAbility* sa) {
    const auto& targets = sa->getTargets();
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            card->setTapped(true);
        }
    }
}

// ============================================================
// UntapEffect
// ============================================================

void UntapEffect::resolve(SpellAbility* sa) {
    const auto& targets = sa->getTargets();
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            card->setTapped(false);
        }
    }
}

// ============================================================
// PumpEffect
// ============================================================

void PumpEffect::resolve(SpellAbility* sa) {
    int power = getIntParam(sa, "NumPower", 0);
    int toughness = getIntParam(sa, "NumToughness", 0);
    const auto& targets = sa->getTargets();
    for (auto* card : targets.getTargetCards()) {
        if (card && (power != 0 || toughness != 0)) {
            card->addPTBoost(power, toughness);
        }
    }
}

// ============================================================
// TokenEffect
// ============================================================

void TokenEffect::resolve(SpellAbility* sa) {
    int numTokens = getIntParam(sa, "TokenNum", 1);
    auto* player = sa->getActivatingPlayer();
    auto* game = player ? player->getGame() : nullptr;
    if (!game) return;

    std::string tokenName = sa->getParam("TokenScript", "Token");
    std::string tokenColors = sa->getParam("TokenColors", "");
    int power = getIntParam(sa, "TokenPower", 0);
    int toughness = getIntParam(sa, "TokenToughness", 0);

    // Parse token types from "TokenTypes$ Creature.Orc.Warrior"
    std::vector<std::string> tokenTypes;
    std::string typesStr = sa->getParam("TokenTypes");
    if (!typesStr.empty()) {
        auto parts = TextUtil::split(typesStr, '.');
        for (const auto& p : parts) {
            std::string trimmed = TextUtil::trim(p);
            if (!trimmed.empty()) tokenTypes.push_back(trimmed);
        }
    } else {
        tokenTypes.push_back("Creature");
    }

    game->getAction().makeToken(player, tokenName, tokenColors, power, toughness, tokenTypes, numTokens);
}

// ============================================================
// MillEffect
// ============================================================

void MillEffect::resolve(SpellAbility* sa) {
    int numCards = getIntParam(sa, "NumCards", 1);
    const auto& targets = sa->getTargets();
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (targets.hasTargets()) {
        for (auto* player : targets.getTargetPlayers()) {
            if (player && game) {
                game->getAction().mill(player, numCards, sa);
            }
        }
    } else if (auto* player = sa->getActivatingPlayer()) {
        if (game) game->getAction().mill(player, numCards, sa);
    }
}

// ============================================================
// ScryEffect
// ============================================================

void ScryEffect::resolve(SpellAbility* sa) {
    int scryNum = getIntParam(sa, "ScryNum", 1);
    auto* player = sa->getActivatingPlayer();
    if (player && player->getGame()) {
        player->getGame()->getAction().scry(player, scryNum);
    }
}

// ============================================================
// ShuffleEffect
// ============================================================

void ShuffleEffect::resolve(SpellAbility* sa) {
    const auto& targets = sa->getTargets();
    if (targets.hasTargets()) {
        for (auto* player : targets.getTargetPlayers()) {
            if (player) {
                auto* lib = player->getLibrary();
                if (lib) lib->shuffle();
            }
        }
    } else if (auto* player = sa->getActivatingPlayer()) {
        // Default: shuffle own library
        auto* lib = player->getLibrary();
        if (lib) lib->shuffle();
    }
}

// ============================================================
// RevealEffect
// ============================================================

void RevealEffect::resolve(SpellAbility* sa) {
    const auto& targets = sa->getTargets();
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (!game) return;
    auto* player = sa->getActivatingPlayer();
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            game->getAction().reveal(card, player);
        }
    }
}

// ============================================================
// FightEffect
// ============================================================

void FightEffect::resolve(SpellAbility* sa) {
    const auto& targets = sa->getTargets();
    const auto& cards = targets.getTargetCards();
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (cards.size() >= 2 && game) {
        game->getAction().fight(cards[0], cards[1], sa);
    }
}

// ============================================================
// GainControlEffect
// ============================================================

void GainControlEffect::resolve(SpellAbility* sa) {
    auto* controller = sa->getActivatingPlayer();
    const auto& targets = sa->getTargets();
    auto* game = controller ? controller->getGame() : nullptr;
    if (!game) return;
    long timestamp = game->getNextTimestamp();
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            card->setController(controller, timestamp);
        }
    }
}

// ============================================================
// ChangeZoneEffect
// ============================================================

void ChangeZoneEffect::resolve(SpellAbility* sa) {
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (!game) return;

    std::string destStr = sa->getParam("Destination", "Graveyard");
    ZoneType destination = parseZoneType(destStr);
    if (destination == ZoneType::COUNT) destination = ZoneType::Graveyard;

    // If targeting specific cards
    const auto& targets = sa->getTargets();
    if (targets.hasTargets()) {
        for (auto* card : targets.getTargetCards()) {
            if (card) {
                game->getAction().moveTo(destination, card, sa);
            }
        }
        // Also handle player targets (e.g., ChangeZone from library)
        for (auto* player : targets.getTargetPlayers()) {
            if (player) {
                std::string originStr = sa->getParam("Origin", "Library");
                ZoneType origin = parseZoneType(originStr);
                if (origin == ZoneType::COUNT) origin = ZoneType::Library;

                auto* originZone = player->getZone(origin);
                if (originZone) {
                    auto cards = originZone->getCards();
                    int numCards = getIntParam(sa, "NumCards", 1);
                    int count = 0;
                    for (auto* card : cards) {
                        if (count >= numCards) break;
                        game->getAction().moveTo(destination, card, sa);
                        count++;
                    }
                }
            }
        }
    }
}

// ============================================================
// ReturnEffect
// ============================================================

void ReturnEffect::resolve(SpellAbility* sa) {
    const auto& targets = sa->getTargets();
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (!game) return;
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            game->getAction().moveToHand(card, sa);
        }
    }
}

// ============================================================
// SetLifeEffect
// ============================================================

void SetLifeEffect::resolve(SpellAbility* sa) {
    int amount = getIntParam(sa, "LifeAmount", 10);
    const auto& targets = sa->getTargets();
    if (targets.hasTargets()) {
        for (auto* player : targets.getTargetPlayers()) {
            if (player) {
                player->setLife(amount);
            }
        }
    }
}

// ============================================================
// PreventDamageEffect
// ============================================================

void PreventDamageEffect::resolve(SpellAbility* sa) {
    int amount = getIntParam(sa, "Amount", 1);
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (!game) return;
    auto& action = game->getAction();

    const auto& targets = sa->getTargets();
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            action.addDamageShield({card, nullptr, amount, false});
        }
    }
    for (auto* player : targets.getTargetPlayers()) {
        if (player) {
            action.addDamageShield({nullptr, player, amount, false});
        }
    }
}

// ============================================================
// ProtectionEffect
// ============================================================

void ProtectionEffect::resolve(SpellAbility* sa) {
    std::string protType = sa->getParam("ProtectionType", "White");
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (!game) return;
    auto& action = game->getAction();

    const auto& targets = sa->getTargets();
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            action.addTempKeyword(card, "Protection." + protType);
        }
    }
}

// ============================================================
// FogEffect
// ============================================================

void FogEffect::resolve(SpellAbility* sa) {
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (!game) return;

    // Global combat-only shield: null targetCard + null targetPlayer = applies to everything
    // amount = 0 means unlimited prevention
    game->getAction().addDamageShield({nullptr, nullptr, 0, true});
}

// ============================================================
// RegenerateEffect
// ============================================================

void RegenerateEffect::resolve(SpellAbility* sa) {
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (!game) return;
    auto& action = game->getAction();

    const auto& targets = sa->getTargets();
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            action.addRegenShield(card);
        }
    }
}

// ============================================================
// SetStateEffect
// ============================================================

void SetStateEffect::resolve(SpellAbility* sa) {
    const auto& targets = sa->getTargets();
    std::string stateStr = sa->getParam("SetState");
    for (auto* card : targets.getTargetCards()) {
        if (card) {
            if (stateStr == "Tapped" || stateStr == "tapped") {
                card->setTapped(true);
            } else if (stateStr == "Untapped" || stateStr == "untapped") {
                card->setTapped(false);
            } else if (stateStr == "PhasedOut" || stateStr == "phased") {
                card->setPhasedOut(true);
            } else if (stateStr == "FaceDown" || stateStr == "facedown") {
                card->setFaceDown(true);
            } else if (stateStr == "FaceUp" || stateStr == "faceup") {
                card->setFaceDown(false);
            } else if (stateStr == "Flipped" || stateStr == "flipped") {
                card->setFlipped(true);
            }
        }
    }
}

// ============================================================
// ExploreEffect
// ============================================================

void ExploreEffect::resolve(SpellAbility* sa) {
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    if (!game) return;
    auto& action = game->getAction();

    const auto& targets = sa->getTargets();
    for (auto* card : targets.getTargetCards()) {
        if (!card) continue;

        Player* controller = card->getController();
        if (!controller) continue;

        auto* library = controller->getLibrary();
        if (!library || library->isEmpty()) continue;

        // Look at top card
        Card* topCard = library->top();
        if (!topCard) continue;

        // Fire Explores trigger
        RunParams params;
        params[AbilityKey::Card] = card;
        game->getTriggerHandler().runTrigger(TriggerType::Explores, std::move(params));

        if (topCard->getCurrentState().getType().isLand()) {
            // Land: reveal and put into hand
            action.reveal(topCard, controller);
            library->remove(topCard);
            auto* hand = controller->getHand();
            hand->add(topCard);
            topCard->setZone(hand);
        } else {
            // Non-land: put into graveyard
            action.moveToGraveyard(topCard);
        }

        // Put a +1/+1 counter on the exploring creature
        card->addCounter(CounterType::P1P1, 1);
    }
}

// ============================================================
// InvestigateEffect
// ============================================================

void InvestigateEffect::resolve(SpellAbility* sa) {
    auto* player = sa->getActivatingPlayer();
    auto* game = player ? player->getGame() : nullptr;
    if (!game) return;

    std::vector<std::string> types = {"Artifact"};
    game->getAction().makeToken(player, "Clue", "C", 0, 2, types, 1);
}

// ============================================================
// BecomeMonarchEffect
// ============================================================

void BecomeMonarchEffect::resolve(SpellAbility* sa) {
    auto* player = sa->getActivatingPlayer();
    if (player && player->getGame()) {
        player->getGame()->getAction().becomeMonarch(player);
    }
}

// ============================================================
// ManaEffect
// ============================================================

void ManaEffect::resolve(SpellAbility* sa) {
    auto* player = sa->getActivatingPlayer();
    if (!player) return;

    std::string manaStr = sa->getParam("Mana", "");
    if (manaStr.empty()) {
        // Try "Amount" param for generic mana
        int amount = getIntParam(sa, "Amount", 1);
        // Parse "Color" param
        std::string color = sa->getParam("Color", "1");
        auto shard = parseShard(color);
        if (shard != ManaCostShard::INVALID) {
            player->getManaPool().addMana(shard, amount);
        }
        return;
    }

    // Parse mana string: "WR" = one W + one R, "WBR" = W + B + R, "3" = 3 colorless
    for (char c : manaStr) {
        std::string shardStr(1, c);
        auto shard = parseShard(shardStr);
        if (shard != ManaCostShard::INVALID) {
            player->getManaPool().addMana(shard);
        } else if (c >= '0' && c <= '9') {
            // Numeric = that many colorless
            int n = c - '0';
            for (int i = 0; i < n; i++) {
                // Add as Snow/colorless
                player->getManaPool().addMana(ManaCostShard::C);
            }
        }
    }
}

// ============================================================
// CharmEffect
// ============================================================

void CharmEffect::resolve(SpellAbility* sa) {
    // A charm/modal effect resolves by choosing one of its sub-abilities
    // Sub-abilities form a linked list via getSubAbility()
    // Count modes by walking the chain
    int numModes = 0;
    for (auto* sub = sa->getSubAbility(); sub != nullptr; sub = sub->getSubAbility()) {
        numModes++;
    }
    if (numModes == 0) return;

    // Prompt player to choose mode (1-indexed)
    PlayerController* ctrl = sa->getActivatingPlayer() ? sa->getActivatingPlayer()->getController() : nullptr;
    int chosen;
    if (ctrl) {
        chosen = ctrl->chooseNumber("Choose a mode", 1, numModes);
    } else {
        chosen = 1; // default to first mode
    }

    // Navigate to chosen sub-ability
    SpellAbility* chosenSA = sa->getSubAbility();
    for (int i = 1; i < chosen && chosenSA != nullptr; i++) {
        chosenSA = chosenSA->getSubAbility();
    }
    if (!chosenSA) return;

    // Resolve the chosen sub-ability via EffectRegistry
    ApiType api = chosenSA->getApi();
    SpellAbilityEffect* effect = EffectRegistry::getEffect(api);
    if (effect) {
        effect->resolve(chosenSA);
    }
}

// ============================================================
// Effect helpers
// ============================================================

static EffectDuration parseEffectDuration(const std::string& s) {
    std::string lower = s;
    for (auto& c : lower) c = tolower(c);
    if (lower == "permanent" || lower == "whileonbattlefield") return EffectDuration::WhileOnBattlefield;
    if (lower == "untilendofturn" || lower == "eot") return EffectDuration::UntilEndOfTurn;
    if (lower == "thisphase") return EffectDuration::ThisPhase;
    if (lower == "untilyournextturn" || lower == "compostmode") return EffectDuration::UntilYourNextTurn;
    if (lower == "untilendofcombat") return EffectDuration::UntilEndOfCombat;
    return EffectDuration::UntilEndOfTurn;
}

static void createEffectStaticAbility(Game* game, Card* effectCard, SpellAbility* sa,
                                       StaticAbilityType type, EffectDuration duration) {
    auto saUnique = std::make_unique<StaticAbility>();
    saUnique->setType(type);
    saUnique->setHostCard(effectCard);
    saUnique->setEffectCard(effectCard);
    saUnique->setDuration(duration);
    saUnique->setTimestamp(game->getNextTimestamp());
    saUnique->setIntrinsic(false);

    // Set affected card if targeted
    const auto& targets = sa->getTargets();
    if (targets.hasTargets()) {
        auto targetCards = targets.getTargetCards();
        if (!targetCards.empty()) {
            saUnique->setAffectedCard(targetCards[0]);
        }
    }

    // Copy relevant params
    if (type == StaticAbilityType::AddKeyword) {
        saUnique->setParam("AddKeyword", sa->getParam("AddKeyword"));
    } else if (type == StaticAbilityType::ModifyPowerToughness) {
        saUnique->setParam("NumPower", sa->getParam("NumPower"));
        saUnique->setParam("NumToughness", sa->getParam("NumToughness"));
    }

    auto* rawSA = saUnique.get();
    game->getStaticAbilityHandler().registerStaticAbility(std::move(saUnique));

    // Immediately apply to affected card
    if (rawSA->getAffectedCard()) {
        game->getStaticAbilityHandler().applyToCard(rawSA->getAffectedCard());
    }
}

// ============================================================
// EffectEffect
// ============================================================

void EffectEffect::resolve(SpellAbility* sa) {
    auto* game = sa->getHostCard() ? sa->getHostCard()->getGame() : nullptr;
    auto* player = sa->getActivatingPlayer();
    if (!game || !player) return;

    // Parse duration
    std::string durStr = sa->getParam("Duration", "UntilEndOfTurn");
    EffectDuration duration = parseEffectDuration(durStr);

    // Determine what the effect does
    std::string saTypeStr = sa->getParam("StaticAbilityType", "");

    // Create Effect game piece
    int cardId = game->getNextCardId();
    auto effectCard = std::make_unique<Card>(cardId, game);
    effectCard->setName(sa->getParam("EffectName", "Effect"));
    effectCard->setGamePieceType(GamePieceType::Effect);
    effectCard->setOwner(player);
    effectCard->setController(player, game->getNextTimestamp());
    if (sa->getHostCard()) {
        effectCard->setEffectSource(sa->getHostCard());
    }
    Card* rawEffect = effectCard.get();
    game->addCard(std::move(effectCard));

    // Move to Command zone
    auto* cmdZone = player->getCommand();
    cmdZone->add(rawEffect);
    rawEffect->setZone(cmdZone);

    // Create static ability and register based on type
    if (saTypeStr == "AddKeyword" || sa->hasParam("AddKeyword")) {
        createEffectStaticAbility(game, rawEffect, sa, StaticAbilityType::AddKeyword, duration);
    } else if (saTypeStr == "ModifyPowerToughness" || saTypeStr == "Pump") {
        createEffectStaticAbility(game, rawEffect, sa, StaticAbilityType::ModifyPowerToughness, duration);
    }
    // Future: "Execute" param → delayed trigger registration
}

} // namespace forge
