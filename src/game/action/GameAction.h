#pragma once

#include "game/ZoneType.h"
#include "game/action/DamageShield.h"

#include <memory>
#include <vector>
#include <utility>

namespace forge {

// Forward declarations
class Game;
class Card;
class Player;
class SpellAbility;

// GameAction: central orchestrator for all game state changes
// Maps to forge.game.GameAction (~2908 lines in Java)
//
// All zone transitions, state-based actions, damage dealing,
// reveals, and game initialization flow through this class.
// GameAction coordinates between Zone, Card, Player, TriggerHandler,
// ReplacementHandler, StaticAbilityHandler, MagicStack, and PhaseHandler.
class GameAction {
public:
    explicit GameAction(Game* game);
    ~GameAction() = default;

    Game* getGame() const { return game_; }

    // === Zone transitions ===
    void moveTo(ZoneType destination, Card* card, SpellAbility* sa = nullptr);
    void moveToGraveyard(Card* card, SpellAbility* sa = nullptr);
    void moveToHand(Card* card, SpellAbility* sa = nullptr);
    void moveToPlay(Card* card, SpellAbility* sa = nullptr);
    void moveToLibrary(Card* card, SpellAbility* sa = nullptr, int libraryPosition = 0);
    void moveToStack(Card* card, SpellAbility* sa);
    void exile(Card* card, SpellAbility* sa = nullptr);
    void ceaseToExist(Card* card);
    void sacrifice(Card* card, SpellAbility* sa = nullptr);
    void destroy(Card* card, SpellAbility* sa = nullptr);

    // === State-based actions ===
    bool checkStateEffects();
    void checkStaticAbilities();
    bool checkGameOverCondition();

    // === Drawing ===
    void drawCards(Player* player, int numCards);

    // === Mulligan ===
    void mulligan(Player* player);

    // === Damage pipeline ===
    void dealDamage(Card* source, Card* target, int amount, bool isCombat, SpellAbility* sa = nullptr);
    void dealDamageToPlayer(Card* source, Player* target, int amount, bool isCombat, SpellAbility* sa = nullptr);

    // === Reveal ===
    void reveal(Card* card, Player* toPlayer = nullptr);

    // === Discard ===
    void discard(Player* player, int numCards, SpellAbility* sa = nullptr);

    // === Mill ===
    void mill(Player* player, int numCards, SpellAbility* sa = nullptr);

    // === Scry ===
    void scry(Player* player, int numCards);

    // === Fight ===
    void fight(Card* a, Card* b, SpellAbility* sa = nullptr);

    // === Token creation ===
    void makeToken(Player* controller, const std::string& tokenName,
                   const std::string& tokenColors, int power, int toughness,
                   const std::vector<std::string>& types, int numTokens = 1);

    // === Monarch / Initiative ===
    void becomeMonarch(Player* player);
    void takeInitiative(Player* player);

    // === Game initialization ===
    void startGame(Player* firstPlayer);

    // === Damage prevention shields ===
    void addDamageShield(const DamageShield& shield);
    void clearDamageShields();
    int preventDamage(Card* target, int amount, bool isCombat);
    int preventDamageToPlayer(Player* target, int amount, bool isCombat);

    // === Regeneration shields ===
    void addRegenShield(Card* card);
    void clearRegenShields();
    bool hasRegenShield(Card* card) const;
    void consumeRegenShield(Card* card);

    // === Temporary keywords (e.g., Protection.White) ===
    void addTempKeyword(Card* card, const std::string& keyword);
    void clearTempKeywords();
    bool hasTempKeyword(Card* card, const std::string& keyword) const;

    // === Temporary PT boosts ===
    void addTempPTBoost(Card* card, int power, int toughness);
    void clearTempPTBoosts();

private:
    // Zone transition helpers
    class Zone* getDestinationZone(ZoneType destination, Card* card);
    void updateCardStateOnZoneChange(Card* card, ZoneType origin, ZoneType destination);
    bool canBeDestroyed(Card* card) const;
    bool hasIndestructible(Card* card) const;
    bool hasKeyword(Card* card, const std::string& keyword) const;

    Game* game_;

    // Damage prevention shields
    std::vector<DamageShield> damageShields_;

    // Regeneration shields
    std::vector<RegenShield> regenShields_;

    // Temporary keywords (card -> keyword)
    std::vector<std::pair<Card*, std::string>> tempKeywords_;

    // Temporary PT boosts (card -> timestamp)
    std::vector<std::pair<Card*, long>> tempPTBoosts_;
};

} // namespace forge
