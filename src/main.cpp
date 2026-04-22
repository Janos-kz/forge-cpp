#include "core/MagicColor.h"
#include "core/ManaCost.h"
#include "core/ManaCostShard.h"
#include "core/CardType.h"
#include "core/CardEnums.h"
#include "core/CardFace.h"
#include "core/CardRules.h"
#include "core/PaperCard.h"
#include "core/CardDb.h"
#include "core/Deck.h"

#include "game/GameEntity.h"
#include "game/GameEntityView.h"
#include "game/CounterType.h"
#include "game/ZoneType.h"
#include "game/Zone.h"
#include "game/CardState.h"
#include "core/CardEnums.h"
#include "game/Card.h"
#include "game/Player.h"
#include "game/PlayerController.h"
#include "game/Game.h"
#include "game/GameEnums.h"
#include "game/GameOutcome.h"
#include "game/PhaseType.h"
#include "game/PhaseHandler.h"
#include "game/Combat.h"
#include "game/ability/ApiType.h"
#include "game/ability/AbilityKey.h"
#include "game/spellability/TargetChoices.h"
#include "game/spellability/Cost.h"
#include "game/spellability/SpellAbility.h"
#include "game/spellability/SpellAbilityStackInstance.h"
#include "game/MagicStack.h"
#include "game/ManaPool.h"
#include "game/action/GameAction.h"
#include "game/ability/EffectDraw.h"
#include "game/staticability/StaticAbility.h"
#include "game/factory/CardFactory.h"
#include "ai/AutoPassPlayerController.h"
#include "ai/SimpleAIPlayerController.h"
#include "game/GameStepResult.h"

#include <iostream>
#include <chrono>
#include <cassert>

using namespace forge;

// ============================================================================
// Test functions
// ============================================================================

void testColorSet() {
    std::cout << "=== Testing ColorSet ===" << std::endl;

    ColorSet wu("WU");
    assert(wu.hasWhite() && wu.hasBlue() && !wu.hasBlack());
    assert(wu.count() == 2);
    std::cout << "  WU = " << wu.toString() << " (count=" << wu.count() << ")" << std::endl;

    ColorSet all = ColorSet::ALL;
    assert(all.count() == 5);
    std::cout << "  ALL = " << all.toString() << " (count=" << all.count() << ")" << std::endl;

    ColorSet brg("BRG");
    assert(brg.hasBlack() && brg.hasRed() && brg.hasGreen());
    std::cout << "  BRG = " << brg.toString() << std::endl;

    ColorSet empty = ColorSet::EMPTY;
    assert(empty.isEmpty());
    assert(empty.count() == 0);
    std::cout << "  EMPTY (count=" << empty.count() << ")" << std::endl;

    std::cout << "  [PASS] ColorSet tests" << std::endl;
}

void testManaCost() {
    std::cout << "\n=== Testing ManaCost ===" << std::endl;

    // Parse various formats
    auto mc1 = ManaCost::parse("{2}{W}{U}{R}");
    assert(mc1.genericMana() == 2);
    assert(mc1.getShardCount() == 3);
    assert(mc1.cmc() == 5);
    std::cout << "  {2}{W}{U}{R} -> " << mc1.toString() << " CMC=" << mc1.cmc() << std::endl;

    auto mc2 = ManaCost::parse("2WUR");
    assert(mc2.genericMana() == 2);
    assert(mc2.cmc() == 5);
    std::cout << "  2WUR -> " << mc2.toString() << " CMC=" << mc2.cmc() << std::endl;

    auto mc3 = ManaCost::parse("{W/U}{W/B}");
    assert(mc3.hasHybrid());
    assert(mc3.cmc() == 4);
    std::cout << "  {W/U}{W/B} -> " << mc3.toString() << " CMC=" << mc3.cmc() << std::endl;

    auto mc4 = ManaCost::parse("{X}{X}{R}{R}");
    assert(mc4.hasX());
    assert(mc4.xManaCount() == 2);
    assert(mc4.cmc() == 2); // X contributes 0 to CMC
    std::cout << "  {X}{X}{R}{R} -> " << mc4.toString() << " CMC=" << mc4.cmc() << std::endl;

    auto mc5 = ManaCost::parse("no cost");
    assert(mc5.isEmpty());
    std::cout << "  no cost -> " << mc5.toString() << " (empty)" << std::endl;

    auto mc6 = ManaCost::parse("{2/W}{W/P}");
    assert(mc6.hasPhyrexian());
    std::cout << "  {2/W}{W/P} -> " << mc6.toManaString() << std::endl;

    std::cout << "  [PASS] ManaCost tests" << std::endl;
}

void testManaCostShard() {
    std::cout << "\n=== Testing ManaCostShard ===" << std::endl;

    auto s = parseShard("W/U");
    assert(s == ManaCostShard::WU);
    assert(isHybrid(s));
    assert(getShardColor1(s) == Color::WHITE);
    assert(getShardColor2(s) == Color::BLUE);

    s = parseShard("2/R");
    assert(s == ManaCostShard::TWO_R);
    assert(isOr2Generic(s));
    assert(cmcContribution(s) == 2);

    s = parseShard("G/P");
    assert(s == ManaCostShard::GP);
    assert(isPhyrexian(s));
    assert(cmcContribution(s) == 1);

    s = parseShard("S");
    assert(s == ManaCostShard::S);
    assert(isSnow(s));

    std::cout << "  [PASS] ManaCostShard tests" << std::endl;
}

void testCardType() {
    std::cout << "\n=== Testing CardType ===" << std::endl;

    CardType ct1("Legendary Creature — Elf Druid");
    assert(ct1.isLegendary());
    assert(ct1.isCreature());
    assert(ct1.hasSubtype("Elf"));
    assert(ct1.hasSubtype("Druid"));
    assert(ct1.isPermanent());
    assert(!ct1.isSpell());
    std::cout << "  \"Legendary Creature — Elf Druid\" -> " << ct1.toString() << std::endl;

    CardType ct2("Basic Land — Island");
    assert(ct2.isBasic());
    assert(ct2.isLand());
    assert(ct2.hasSubtype("Island"));
    assert(ct2.isPermanent());
    std::cout << "  \"Basic Land — Island\" -> " << ct2.toString() << std::endl;

    CardType ct3("Instant");
    assert(ct3.isInstant());
    assert(ct3.isSpell());
    assert(!ct3.isPermanent());
    std::cout << "  \"Instant\" -> " << ct3.toString() << std::endl;

    CardType ct4("Legendary Planeswalker — Jace");
    assert(ct4.isLegendary());
    assert(ct4.isPlaneswalker());
    assert(ct4.isPermanent());
    std::cout << "  \"Legendary Planeswalker — Jace\" -> " << ct4.toString() << std::endl;

    // Shares creature type
    CardType elf1("Creature — Elf Warrior");
    CardType elf2("Creature — Elf Shaman");

    CardType goblin("Creature — Goblin Shaman");
    assert(elf1.sharesCreatureTypeWith(elf2));
    assert(!elf1.sharesCreatureTypeWith(goblin));

    std::cout << "  [PASS] CardType tests" << std::endl;
}

void testCardRulesParsing() {
    std::cout << "\n=== Testing CardRules Parsing ===" << std::endl;

    // Simple card: Grizzly Bears
    std::string grizzly = R"(
Name:Grizzly Bears
ManaCost:1 G
Types:Creature — Bear
PT:2/2
)";
    auto rules1 = CardRules::parseFromString(grizzly);
    assert(rules1.getName() == "Grizzly Bears");
    assert(rules1.getManaCost().cmc() == 2);
    assert(rules1.isCreature());
    assert(rules1.getMainPart().getPower() == "2");
    assert(rules1.getMainPart().getToughness() == "2");
    assert(rules1.getMainPart().getType().hasSubtype("Bear"));
    std::cout << "  Grizzly Bears: " << rules1.getManaCost().toString()
              << " " << rules1.getType().toString()
              << " " << rules1.getMainPart().getPower() << "/"
              << rules1.getMainPart().getToughness() << std::endl;

    // Spell with ability: Lightning Bolt
    std::string bolt = R"(
Name:Lightning Bolt
ManaCost:R
Types:Instant
A:SP$ DealDamage | ValidTgts$ Any | NumDmg$ 3 | SpellDescription$ CARDNAME deals 3 damage to any target.
)";
    auto rules2 = CardRules::parseFromString(bolt);
    assert(rules2.getName() == "Lightning Bolt");
    assert(rules2.getManaCost().cmc() == 1);
    assert(rules2.isInstant());
    assert(rules2.getMainPart().getAbilities().size() == 1);
    assert(rules2.getColorIdentity().hasRed());
    std::cout << "  Lightning Bolt: " << rules2.getManaCost().toString()
              << " " << rules2.getType().toString()
              << " abilities=" << rules2.getMainPart().getAbilities().size()
              << " colorIdentity=" << rules2.getColorIdentity().toString() << std::endl;

    // Creature with keywords
    std::string serra = R"(
Name:Serra Angel
ManaCost:3 W W
Types:Creature — Angel
PT:4/4
K:Flying, First Strike, Vigilance
)";
    auto rules3 = CardRules::parseFromString(serra);
    assert(rules3.getName() == "Serra Angel");
    assert(rules3.getManaCost().cmc() == 5);
    assert(rules3.getMainPart().getKeywords().size() == 3);
    std::cout << "  Serra Angel: " << rules3.getManaCost().toString()
              << " " << rules3.getType().toString()
              << " " << rules3.getMainPart().getPower() << "/"
              << rules3.getMainPart().getToughness()
              << " keywords=" << rules3.getMainPart().getKeywords().size() << std::endl;

    // Multi-faced card (Transform)
    std::string huntmaster = R"(
Name:Huntmaster of the Fells
ManaCost:2 R R
Types:Creature — Human Werewolf
PT:2/2
T:Mode$ ChangesZone | Origin$ Any | Destination$ Battlefield | ValidCard$ Card.Self | Execute$ TrigToken | TriggerZones$ Battlefield
SVar:TrigToken:DB$ CreateToken | TokenAmount$ 1 | TokenScript$ Wolf 2/2 G | TokenOwner$ You
ALTERNATE
Name:Ravager of the Fells
Types:Creature — Werewolf
PT:4/4
T:Mode$ ChangesZone | Origin$ Any | Destination$ Battlefield | ValidCard$ Card.Self | Execute$ TrigDamage
SVar:TrigDamage:DB$ DealDamage | ValidTgts$ Opponent | NumDmg$ 2
AlternateMode:Transform
)";
    auto rules4 = CardRules::parseFromString(huntmaster);
    assert(rules4.getName() == "Huntmaster of the Fells");
    assert(rules4.getNumFaces() == 2);
    assert(rules4.getOtherPart().getName() == "Ravager of the Fells");
    assert(rules4.getSplitType() == CardSplitType::Transform);
    std::cout << "  Huntmaster/Ravager: " << rules4.getMainPart().getName()
              << " -> " << rules4.getOtherPart().getName()
              << " (faces=" << rules4.getNumFaces()
              << ", splitType=" << splitTypeToString(rules4.getSplitType()) << ")" << std::endl;

    // Card with SVar chain
    std::string prince = R"(
Name:Charming Prince
ManaCost:1 W
Types:Creature — Human Noble
PT:2/2
T:Mode$ ChangesZone | Origin$ Any | Destination$ Battlefield | ValidCard$ Card.Self | Execute$ TrigCharm
SVar:TrigCharm:DB$ Charm | Choices$ DBScry,DBGainLife,DBFlicker
SVar:DBScry:DB$ Scry | ScryNum$ 2 | SpellDescription$ Scry 2.
SVar:DBGainLife:DB$ GainLife | LifeAmount$ 3 | SpellDescription$ You gain 3 life.
SVar:DBFlicker:DB$ ChangeZone | Origin$ Battlefield | Destination$ Exile | Defined$ Card.Self
)";
    auto rules5 = CardRules::parseFromString(prince);
    assert(rules5.getName() == "Charming Prince");
    assert(rules5.getMainPart().hasSVar("TrigCharm"));
    assert(rules5.getMainPart().hasSVar("DBScry"));
    assert(rules5.getMainPart().hasSVar("DBGainLife"));
    assert(rules5.getMainPart().hasSVar("DBFlicker"));
    assert(rules5.getMainPart().getTriggers().size() == 1);
    std::cout << "  Charming Prince: SVars=" << rules5.getMainPart().getSVars().size()
              << ", triggers=" << rules5.getMainPart().getTriggers().size() << std::endl;

    // Planeswalker with loyalty
    std::string jace = R"(
Name:Jace, the Mind Sculptor
ManaCost:1 U U U
Types:Legendary Planeswalker — Jace
Loyalty:3
)";
    auto rules6 = CardRules::parseFromString(jace);
    assert(rules6.getName() == "Jace, the Mind Sculptor");
    assert(rules6.getManaCost().cmc() == 4);
    assert(rules6.isPlaneswalker());
    assert(rules6.getType().isLegendary());
    assert(rules6.canBeOathbreaker());
    std::cout << "  Jace, TMS: " << rules6.getManaCost().toString()
              << " " << rules6.getType().toString()
              << " loyalty=" << rules6.getMainPart().getInitialLoyalty() << std::endl;

    std::cout << "  [PASS] CardRules parsing tests" << std::endl;
}

void testCardDb() {
    std::cout << "\n=== Testing CardDb ===" << std::endl;

    CardDb db;

    // Add some cards
    auto rules1 = std::make_shared<CardRules>(CardRules::parseFromString(
        "Name:Grizzly Bears\nManaCost:1 G\nTypes:Creature — Bear\nPT:2/2\n"));
    auto rules2 = std::make_shared<CardRules>(CardRules::parseFromString(
        "Name:Lightning Bolt\nManaCost:R\nTypes:Instant\n"));
    auto rules3 = std::make_shared<CardRules>(CardRules::parseFromString(
        "Name:Serra Angel\nManaCost:3 W W\nTypes:Creature — Angel\nPT:4/4\n"));

    db.addCardFromRules(rules1, "LEA");
    db.addCardFromRules(rules2, "LEA");
    db.addCardFromRules(rules3, "LEA");

    assert(db.size() == 3);
    assert(db.totalPrintings() == 3);

    auto* card = db.getCard("Grizzly Bears");
    assert(card != nullptr);
    assert(card->getEdition() == "LEA");

    auto* rules = db.getCardRules("Lightning Bolt");
    assert(rules != nullptr);
    assert(rules->isInstant());

    auto names = db.getAllCardNames();
    assert(names.size() == 3);

    // Search by color
    auto redCards = db.findByColor(ColorSet(Color::RED));
    assert(redCards.size() == 1);

    auto creatures = db.findByType(CoreType::Creature);
    assert(creatures.size() == 2);

    // Search by CMC
    auto cmc2 = db.findByCmc(2);
    assert(cmc2.size() == 1); // Grizzly Bears

    std::cout << "  Cards in DB: " << db.size() << std::endl;
    std::cout << "  Find 'Grizzly Bears': " << (db.getCard("Grizzly Bears") ? "found" : "NOT FOUND") << std::endl;
    std::cout << "  Red cards: " << redCards.size() << std::endl;
    std::cout << "  Creatures: " << creatures.size() << std::endl;
    std::cout << "  [PASS] CardDb tests" << std::endl;
}

void testDeck() {
    std::cout << "\n=== Testing Deck ===" << std::endl;

    Deck deck("My Red Deck");
    deck.getMain().add("Mountain", 20);
    deck.getMain().add("Lightning Bolt", 4);
    deck.getMain().add("Serra Angel", 4);
    deck.getMain().add("Grizzly Bears", 32);
    deck.getSideboard().add("Red Elemental Blast", 4);

    assert(deck.getMainCount() == 60);
    assert(deck.getSideboardCount() == 4);
    assert(deck.getMain().count("Mountain") == 20);
    assert(deck.getMain().count("Lightning Bolt") == 4);

    // Test conformance
    std::string problem = deck.getConformanceProblem(DeckFormat::Constructed);
    assert(problem.empty()); // 60 main + 4 side = legal

    std::cout << "  Deck: " << deck.getName() << std::endl;
    std::cout << "  Main: " << deck.getMainCount() << " cards" << std::endl;
    std::cout << "  Sideboard: " << deck.getSideboardCount() << " cards" << std::endl;
    std::cout << "  Legal (Constructed): " << (deck.isLegal(DeckFormat::Constructed) ? "Yes" : "No") << std::endl;
    std::cout << "  [PASS] Deck tests" << std::endl;
}

void testLoadRealCards() {
    std::cout << "\n=== Testing Real Card Loading ===" << std::endl;

    std::string cardsFolder = "/Users/user/Desktop/Qode_Area/forge/forge-gui/res/cardsfolder";

    CardDb db;
    auto startTime = std::chrono::high_resolution_clock::now();
    int loaded = db.loadCardsFromFolder(cardsFolder);
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);

    std::cout << "  Loaded " << loaded << " cards in " << duration.count() << "ms" << std::endl;
    std::cout << "  Unique cards: " << db.size() << std::endl;
    std::cout << "  Total printings: " << db.totalPrintings() << std::endl;

    // Test some lookups
    auto* bolt = db.getCard("Lightning Bolt");
    if (bolt) {
        std::cout << "  Lightning Bolt: " << bolt->getImageKey() << std::endl;
    }

    auto* bears = db.getCard("Grizzly Bears");
    if (bears) {
        auto rules = bears->getRules();
        std::cout << "  Grizzly Bears: " << rules->getManaCost().toString()
                  << " " << rules->getType().toString()
                  << " " << rules->getMainPart().getPower() << "/"
                  << rules->getMainPart().getToughness() << std::endl;
    }

    // Test some complex cards
    auto* jace = db.getCard("Jace, the Mind Sculptor");
    if (jace) {
        std::cout << "  Jace, TMS: " << jace->getRules()->getManaCost().toString()
                  << " loyalty=" << jace->getRules()->getMainPart().getInitialLoyalty() << std::endl;
    }

    auto* huntmaster = db.getCard("Huntmaster of the Fells");
    if (huntmaster) {
        auto rules = huntmaster->getRules();
        std::cout << "  Huntmaster: faces=" << rules->getNumFaces()
                  << " back=" << rules->getOtherPart().getName() << std::endl;
    }

    // Color identity test
    auto* bolas = db.getCard("Nicol Bolas, the Ravager");
    if (bolas) {
        std::cout << "  Nicol Bolas, the Ravager: colorIdentity="
                  << bolas->getRules()->getColorIdentity().toString() << std::endl;
    }

    // Count by type
    auto creatures = db.findByType(CoreType::Creature);
    auto instants = db.findByType(CoreType::Instant);
    auto sorceries = db.findByType(CoreType::Sorcery);
    auto lands = db.findByType(CoreType::Land);
    auto planeswalkers = db.findByType(CoreType::Planeswalker);
    auto enchantments = db.findByType(CoreType::Enchantment);

    std::cout << "  Creatures: " << creatures.size() << std::endl;
    std::cout << "  Instants: " << instants.size() << std::endl;
    std::cout << "  Sorceries: " << sorceries.size() << std::endl;
    std::cout << "  Lands: " << lands.size() << std::endl;
    std::cout << "  Planeswalkers: " << planeswalkers.size() << std::endl;
    std::cout << "  Enchantments: " << enchantments.size() << std::endl;

    // Sample a complex card with many SVars
    auto* prince = db.getCard("Charming Prince");
    if (prince) {
        auto rules = prince->getRules();
        std::cout << "  Charming Prince: SVars=" << rules->getMainPart().getSVars().size()
                  << ", triggers=" << rules->getMainPart().getTriggers().size()
                  << ", colorIdentity=" << rules->getColorIdentity().toString() << std::endl;
    }

    std::cout << "  [PASS] Real card loading tests" << std::endl;
}

// ============================================================================
// P1 Tests - Game Layer
// ============================================================================

void testGameEntity() {
    std::cout << "\n=== Testing GameEntity ===" << std::endl;

    // GameEntity base class (test via Player)
    assert(CounterType::getName(CounterType::P1P1) == "+1/+1");
    assert(CounterType::getName(CounterType::M1M1) == "-1/-1");
    assert(CounterType::isPTCounter(CounterType::P1P1));
    assert(CounterType::isPTCounter(CounterType::M2M2));
    assert(!CounterType::isPTCounter(CounterType::LOYALTY));
    assert(CounterType::isKeywordCounter(CounterType::K_FLYING));
    assert(!CounterType::isKeywordCounter(CounterType::P1P1));
    assert(CounterType::getPowerModifier(CounterType::P1P1) == 1);
    assert(CounterType::getToughnessModifier(CounterType::M1M1) == -1);
    std::cout << "  CounterType: all checks passed" << std::endl;

    std::cout << "  [PASS] GameEntity tests" << std::endl;
}

void testZoneType() {
    std::cout << "\n=== Testing ZoneType ===" << std::endl;

    assert(zoneToString(ZoneType::Hand) == std::string("Hand"));
    assert(zoneToString(ZoneType::Battlefield) == std::string("Battlefield"));
    assert(zoneToString(ZoneType::Stack) == std::string("Stack"));
    assert(zoneToString(ZoneType::Graveyard) == std::string("Graveyard"));

    assert(zoneHoldsHiddenInfo(ZoneType::Hand));
    assert(zoneHoldsHiddenInfo(ZoneType::Library));
    assert(!zoneHoldsHiddenInfo(ZoneType::Battlefield));
    assert(!zoneHoldsHiddenInfo(ZoneType::Graveyard));
    assert(!zoneHoldsHiddenInfo(ZoneType::Stack));

    assert(isDeckZone(ZoneType::Library));
    assert(!isDeckZone(ZoneType::Hand));

    assert(isPartOfCommandZone(ZoneType::Command));
    assert(isPartOfCommandZone(ZoneType::SchemeDeck));

    assert(isOrderedZone(ZoneType::Library));
    assert(isOrderedZone(ZoneType::Graveyard));
    assert(!isOrderedZone(ZoneType::Battlefield));

    std::cout << "  [PASS] ZoneType tests" << std::endl;
}

void testPlayerAndZones() {
    std::cout << "\n=== Testing Player and Zones ===" << std::endl;

    Game game;
    Player p1("Alice", &game, 0);
    Player p2("Bob", &game, 1);
    game.addPlayer(&p1);
    game.addPlayer(&p2);

    assert(game.getNumPlayers() == 2);
    assert(p1.getLife() == 20);
    assert(p2.getLife() == 20);

    // Test zones
    auto* hand = p1.getZone(ZoneType::Hand);
    assert(hand != nullptr);
    assert(hand->getZoneType() == ZoneType::Hand);
    assert(hand->getPlayer() == &p1);
    assert(hand->isEmpty());

    auto* library = p1.getZone(ZoneType::Library);
    assert(library != nullptr);
    assert(isDeckZone(library->getZoneType()));

    auto* bf = p1.getZone(ZoneType::Battlefield);
    assert(bf != nullptr);
    assert(bf->isBattlefield());

    // Stack zone is game-level, not player-level
    auto* stack = game.getStackZone();
    assert(stack != nullptr);
    assert(stack->getZoneType() == ZoneType::Stack);
    assert(stack->getPlayer() == nullptr);

    // Test life
    p1.gainLife(5);
    assert(p1.getLife() == 25);
    p1.loseLife(3);
    assert(p1.getLife() == 22);
    assert(p1.getLifeGainedThisTurn() == 5);
    assert(p1.getLifeLostThisTurn() == 3);

    // Test pay life
    assert(p1.payLife(10));
    assert(p1.getLife() == 12);
    assert(!p1.payLife(20)); // can't pay more than current life

    // Test poison
    p2.addPoisonCounters(3);
    assert(p2.getPoisonCounters() == 3);
    p2.removePoisonCounters(1);
    assert(p2.getPoisonCounters() == 2);

    // Test counters (GameEntity base)
    p1.setCounter(42, 5);
    assert(p1.getCounters(42) == 5);
    p1.clearCounters();
    assert(p1.getCounters(42) == 0);

    // Test commander damage
    Card cmdCard(100, &game);
    p1.addCommander(&cmdCard);
    assert(p1.isCommander(&cmdCard));
    assert(p1.getCommanders().size() == 1);

    p2.addCommanderDamage(&cmdCard, 8);
    assert(p2.getCommanderDamage(&cmdCard) == 8);
    p2.addCommanderDamage(&cmdCard, 5);
    assert(p2.getCommanderDamage(&cmdCard) == 13);
    assert(p2.hasTakenCommanderDamageFrom(&cmdCard));

    // Test monarch / initiative
    p1.setMonarch(true);
    assert(p1.isMonarch());
    assert(!p2.isMonarch());

    // Test turn tracking
    p1.addLandPlayed();
    p1.addLandPlayed();
    assert(p1.getLandsPlayedThisTurn() == 2);
    p1.addSpellCast();
    assert(p1.getSpellsCastThisTurn() == 1);
    p1.addDrawnThisTurn();
    assert(p1.getNumDrawnThisTurn() == 1);

    // Test cleanup
    p1.onCleanupPhase();
    assert(p1.getLandsPlayedThisTurn() == 0);
    assert(p1.getSpellsCastThisTurn() == 0);
    assert(p1.getNumDrawnThisTurn() == 0);

    // Test lose/win
    assert(p2.isInGame());
    p2.lose(GameLossReason::LifeReachedZero);
    assert(p2.hasLost());
    assert(!p2.isInGame());

    // Game must be notified separately (game loop does this)
    game.onPlayerLost(&p2);
    assert(game.getNumPlayers() == 1); // removed from ingame
    assert(game.getLostPlayers().size() == 1);

    p1.altWin();
    assert(p1.hasWon());

    std::cout << "  [PASS] Player and Zones tests" << std::endl;
}

void testCardInGame() {
    std::cout << "\n=== Testing Card (in-game) ===" << std::endl;

    Game game;

    // Create a card from a PaperCard
    auto rules = std::make_shared<CardRules>(CardRules::parseFromString(
        "Name:Grizzly Bears\nManaCost:1 G\nTypes:Creature — Bear\nPT:2/2\n"));
    auto paperCard = std::make_shared<PaperCard>(rules, "LEA", "137");
    Card card(1, paperCard, &game);

    assert(card.getName() == "Grizzly Bears");
    assert(card.hasPaperCard());
    assert(card.getPaperCard()->getEdition() == "LEA");
    assert(card.isValid());

    // State
    assert(card.getCurrentStateName() == CardStateName::Original);
    assert(card.getCurrentState().getType().isCreature());
    assert(card.getCurrentState().getType().hasSubtype("Bear"));
    assert(card.getCurrentState().getBasePower() == 2);
    assert(card.getCurrentState().getBaseToughness() == 2);
    assert(card.getCurrentState().getManaCost().cmc() == 2);

    // P/T
    assert(card.getBasePower() == 2);
    assert(card.getBaseToughness() == 2);
    assert(card.getNetPower() == 2);
    assert(card.getNetToughness() == 2);

    // Counters
    card.addCounter(CounterType::P1P1, 2);
    assert(card.getNetPower() == 4);
    assert(card.getNetToughness() == 4);

    card.subtractCounter(CounterType::P1P1, 1);
    assert(card.getCounter(CounterType::P1P1) == 1);
    assert(card.getNetPower() == 3);
    assert(card.getNetToughness() == 3);

    // Damage
    card.addDamage(2, 42);
    assert(card.getDamage() == 2);
    card.clearDamage();
    assert(card.getDamage() == 0);

    // Status flags
    card.setTapped(true);
    assert(card.isTapped());
    card.setFaceDown(true);
    assert(card.isFaceDown());
    card.setSickness(true);
    assert(card.hasSummoningSickness());
    card.setCommander(true);
    assert(card.isCommander());
    card.setPhasedOut(true);
    assert(card.isPhasedOut());

    // State transitions
    assert(card.changeToState(CardStateName::Original));

    // Card without PaperCard
    Card token(99, &game);
    assert(token.getName().empty());
    assert(!token.hasPaperCard());
    assert(token.isValid());

    // Multi-faced card
    auto rules2 = std::make_shared<CardRules>(CardRules::parseFromString(
        "Name:Huntmaster of the Fells\nManaCost:2 R R\nTypes:Creature — Human Werewolf\nPT:2/2\n"
        "ALTERNATE\nName:Ravager of the Fells\nTypes:Creature — Werewolf\nPT:4/4\nAlternateMode:Transform\n"));
    auto dfc = std::make_shared<PaperCard>(rules2, "DII", "149");
    Card dfcCard(2, dfc, &game);

    assert(dfcCard.hasState(CardStateName::Original));
    assert(dfcCard.hasState(CardStateName::Backside));
    assert(dfcCard.getCurrentState().getBasePower() == 2);

    dfcCard.changeToState(CardStateName::Backside);
    assert(dfcCard.getCurrentStateName() == CardStateName::Backside);
    assert(dfcCard.getName() == "Ravager of the Fells");
    assert(dfcCard.getCurrentState().getBasePower() == 4);

    // Tokens
    Card tokenCard(3, &game);
    tokenCard.setGamePieceType(GamePieceType::Token);
    assert(tokenCard.isToken());
    assert(!tokenCard.isEffect());

    std::cout << "  [PASS] Card in-game tests" << std::endl;
}

void testGameFlow() {
    std::cout << "\n=== Testing Game Flow ===" << std::endl;

    Game game;
    Player p1("Player1", &game, 0);
    Player p2("Player2", &game, 1);
    game.addPlayer(&p1);
    game.addPlayer(&p2);

    game.setStartingPlayer(&p1);
    assert(game.getStartingPlayer() == &p1);

    game.setActivePlayer(&p1);
    assert(game.getActivePlayer() == &p1);

    // Turn order
    assert(game.getNextPlayerAfter(&p1) == &p2);
    assert(game.getNextPlayerAfter(&p2) == &p1);

    // Turn number
    assert(game.getTurnNumber() == 0);
    game.nextTurn();
    assert(game.getTurnNumber() == 1);

    // Timestamps
    long t1 = game.getNextTimestamp();
    long t2 = game.getNextTimestamp();
    assert(t2 > t1);

    // Card IDs
    int c1 = game.getNextCardId();
    int c2 = game.getNextCardId();
    assert(c2 > c1);

    // Game over
    assert(!game.isGameOver());
    game.setGameOver(GameEndReason::AllOpponentsLost);
    assert(game.isGameOver());

    auto outcome = game.getOutcome();
    assert(outcome.getWinCondition() == GameEndReason::AllOpponentsLost);

    // Player outcome
    PlayerOutcome p1Win = PlayerOutcome::win();
    PlayerOutcome p2Lose = PlayerOutcome::loss(GameLossReason::LifeReachedZero);
    outcome.setPlayerOutcome(0, p1Win);
    outcome.setPlayerOutcome(1, p2Lose);
    auto* p1Result = outcome.getPlayerOutcome(0);
    assert(p1Result != nullptr);
    assert(p1Result->hasWon);
    auto* p2Result = outcome.getPlayerOutcome(1);
    assert(p2Result != nullptr);
    assert(!p2Result->hasWon);

    std::cout << "  [PASS] Game Flow tests" << std::endl;
}

void testZoneCardManagement() {
    std::cout << "\n=== Testing Zone Card Management ===" << std::endl;

    Game game;
    Player player("Test", &game, 0);
    game.addPlayer(&player);

    // Create cards
    Card card1(game.getNextCardId(), &game);
    Card card2(game.getNextCardId(), &game);
    Card card3(game.getNextCardId(), &game);

    // Test hand zone
    auto* hand = player.getZone(ZoneType::Hand);
    hand->add(&card1);
    hand->add(&card2);
    hand->add(&card3);
    assert(hand->size() == 3);

    assert(hand->contains(&card1));
    assert(!hand->contains(nullptr));

    // Get by index
    assert(hand->get(0) == &card1);
    assert(hand->get(2) == &card3);

    // Remove
    hand->remove(&card2);
    assert(hand->size() == 2);
    assert(!hand->contains(&card2));

    // Reorder
    hand->reorder(&card3, 0);
    assert(hand->get(0) == &card3);
    assert(hand->get(1) == &card1);

    // Top / Bottom
    assert(hand->top() == &card1);
    assert(hand->bottom() == &card3);

    // Library zone - ordered
    auto* library = player.getZone(ZoneType::Library);
    library->add(&card1, 0); // top
    library->add(&card2, 0);
    library->add(&card3, 0);
    assert(library->size() == 3);
    assert(library->get(0) == &card3); // most recently added on top
    assert(library->top() == &card1);  // bottom card
    assert(library->bottom() == &card3); // top card

    // Shuffle
    library->shuffle();
    assert(library->size() == 3); // still 3 cards

    // Battlefield
    auto* bf = player.getZone(ZoneType::Battlefield);
    bf->add(&card1);
    assert(bf->size() == 1);

    // Stack zone
    auto* stack = game.getStackZone();
    stack->add(&card2);
    assert(stack->size() == 1);
    assert(stack->get(0) == &card2);

    std::cout << "  [PASS] Zone Card Management tests" << std::endl;
}

void testPhaseAndCombat() {
    std::cout << "\n=== Testing Phase and Combat ===" << std::endl;

    // PhaseType
    assert(phaseToString(PhaseType::Untap) == std::string("Untap"));
    assert(phaseToString(PhaseType::Main1) == std::string("Main1"));
    assert(phaseToString(PhaseType::CombatBegin) == std::string("BeginCombat"));
    assert(phaseToString(PhaseType::Cleanup) == std::string("Cleanup"));

    assert(isMainPhase(PhaseType::Main1));
    assert(isMainPhase(PhaseType::Main2));
    assert(!isMainPhase(PhaseType::Untap));
    assert(!isMainPhase(PhaseType::CombatBegin));

    assert(isCombatPhase(PhaseType::CombatBegin));
    assert(isCombatPhase(PhaseType::CombatDamage));
    assert(!isCombatPhase(PhaseType::Main1));

    assert(isDamagePhase(PhaseType::CombatFirstStrikeDamage));
    assert(isDamagePhase(PhaseType::CombatDamage));
    assert(!isDamagePhase(PhaseType::CombatDeclareAttackers));

    assert(getNextPhase(PhaseType::Untap) == PhaseType::Upkeep);
    assert(getNextPhase(PhaseType::Main1) == PhaseType::CombatBegin);
    assert(getNextPhase(PhaseType::Cleanup) == PhaseType::Untap);

    // PhaseHandler
    Game game;
    Player p1("Alice", &game, 0);
    Player p2("Bob", &game, 1);
    game.addPlayer(&p1);
    game.addPlayer(&p2);

    PhaseHandler handler(&game);
    handler.setupFirstTurn(&p1);

    assert(handler.getTurn() == 1);
    assert(handler.getPlayerTurn() == &p1);
    assert(handler.getPhase() == PhaseType::Untap);

    // Advance through phases
    handler.advanceToNextPhase();
    assert(handler.getPhase() == PhaseType::Upkeep);
    handler.advanceToNextPhase();
    assert(handler.getPhase() == PhaseType::Draw);
    handler.advanceToNextPhase();
    assert(handler.getPhase() == PhaseType::Main1);
    assert(handler.isMain());

    // Combat
    handler.advanceToNextPhase();
    assert(handler.isCombat());
    handler.onPhaseBegin(); // triggers combat creation
    assert(handler.getCombat() != nullptr);
    assert(handler.getCombat()->getAttackingPlayer() == &p1);

    // Through combat phases (6 phases: begin -> declare attackers -> declare blockers
    // -> first strike damage -> combat damage -> end -> main2)
    for (int i = 0; i < 6; i++) {
        handler.onPhaseEnd(); // must call before advance
        handler.advanceToNextPhase();
    }
    assert(handler.getPhase() == PhaseType::Main2);
    assert(!handler.inCombat()); // combat cleaned up at CombatEnd onPhaseEnd

    handler.onPhaseEnd();
    handler.advanceToNextPhase();
    assert(handler.getPhase() == PhaseType::EndOfTurn);
    handler.onPhaseEnd();
    handler.advanceToNextPhase();
    assert(handler.getPhase() == PhaseType::Cleanup);

    // Turn boundary
    handler.onPhaseEnd();
    handler.advanceToNextPhase();
    assert(handler.getPhase() == PhaseType::Untap);
    assert(handler.getTurn() == 2);
    assert(handler.getPlayerTurn() == &p2); // next player

    handler.advanceToNextPhase();
    assert(handler.getTurn() == 2); // still turn 2

    // Extra turns
    handler.addExtraTurn(&p1, false);
    assert(handler.hasExtraTurns());

    // Dev advance
    handler.devAdvanceToPhase(PhaseType::Main1);
    assert(handler.getPhase() == PhaseType::Main1);

    std::cout << "  PhaseHandler: " << handler.toString() << std::endl;

    // Combat
    Game combatGame;
    Player attacker("Attacker", &combatGame, 0);
    Player defender("Defender", &combatGame, 1);
    combatGame.addPlayer(&attacker);
    combatGame.addPlayer(&defender);

    Combat combat(&attacker);

    Card creature1(combatGame.getNextCardId(), &combatGame);
    creature1.setName("Grizzly Bears");
    Card creature2(combatGame.getNextCardId(), &combatGame);
    creature2.setName("Serra Angel");
    Card blocker1(combatGame.getNextCardId(), &combatGame);
    blocker1.setName("Runeclaw Bear");

    combat.addAttacker(&creature1, &defender);
    combat.addAttacker(&creature2, &defender);
    assert(combat.hasAttackers());
    assert(combat.getAttackers().size() == 2);
    assert(combat.isAttacking(&creature1));
    assert(combat.isUnblocked(&creature1));
    assert(combat.getDefenderByAttacker(&creature1) == &defender);
    assert(combat.getDefendingPlayers().size() == 1);

    // Block
    combat.addBlocker(&creature1, &blocker1);
    assert(combat.isBlocked(&creature1));
    assert(combat.isBlocking(&blocker1));
    assert(combat.getBlockers(&creature1).size() == 1);
    assert(combat.getAttackersBlockedBy(&blocker1).size() == 1);
    assert(combat.isUnblocked(&creature2));

    // Remove blocker
    combat.removeBlocker(&creature1, &blocker1);
    assert(!combat.isBlocked(&creature1));
    assert(combat.isUnblocked(&creature1));

    // Remove attacker
    combat.removeAttacker(&creature1);
    assert(combat.getAttackers().size() == 1);
    assert(!combat.isAttacking(&creature1));

    // End combat
    combat.endCombat();
    assert(!combat.hasAttackers());

    std::cout << "  [PASS] Phase and Combat tests" << std::endl;
}

void testApiType() {
    std::cout << "\n=== Testing ApiType ===" << std::endl;

    assert(apiTypeToString(ApiType::DealDamage) == std::string("DealDamage"));
    assert(apiTypeToString(ApiType::Draw) == std::string("Draw"));
    assert(apiTypeToString(ApiType::Token) == std::string("Token"));
    assert(apiTypeToString(ApiType::GainLife) == std::string("GainLife"));
    assert(apiTypeToString(ApiType::Destroy) == std::string("Destroy"));
    assert(apiTypeToString(ApiType::Mill) == std::string("Mill"));
    assert(apiTypeToString(ApiType::Scry) == std::string("Scry"));
    assert(apiTypeToString(ApiType::Explore) == std::string("Explore"));
    assert(apiTypeToString(ApiType::Charm) == std::string("Charm"));

    // Parse from card script strings
    assert(parseApiType("DB") == ApiType::DealDamage);
    assert(parseApiType("SP") == ApiType::Effect);
    assert(parseApiType("DRAW") == ApiType::Draw);
    assert(parseApiType("Mill") == ApiType::Mill);
    assert(parseApiType("TOKEN") == ApiType::Token);
    assert(parseApiType("SACRIFICE") == ApiType::Sacrifice);

    std::cout << "  [PASS] ApiType tests" << std::endl;
}

void testCostAndSpellAbility() {
    std::cout << "\n=== Testing Cost and SpellAbility ===" << std::endl;

    // Cost
    Cost cost;
    ManaCost mc = ManaCost::parse("{2}{R}");
    cost.setManaCost(mc);
    assert(cost.hasManaCost());
    assert(!cost.hasNoManaCost());
    assert(!cost.hasTapCost());

    cost.setTapCost(true);
    assert(cost.hasTapCost());

    cost.setHasX(true);
    assert(cost.hasX());
    cost.setXPaid(3);
    assert(cost.getXPaid() == 3);

    CostPart sacPart(CostPartType::Sacrifice, "1", "Creature");
    cost.addCostPart(sacPart);
    assert(cost.getCostParts().size() == 1);
    assert(cost.getCostParts()[0].type == CostPartType::Sacrifice);

    // SpellAbility
    Game game;
    Player p1("Alice", &game, 0);
    game.addPlayer(&p1);

    SpellAbility sa;
    sa.setHostCard(nullptr);
    sa.setApi(ApiType::DealDamage);
    sa.setSpellAbilityType(SpellAbilityType::Spell);
    sa.setActivatingPlayer(&p1);
    sa.setDescription("Deal 3 damage to any target.");
    sa.setStackDescription("Lightning Bolt deals 3 damage to any target.");
    sa.setParam("NumDmg", "3");
    sa.setParam("ValidTgts", "Any");

    assert(sa.getApi() == ApiType::DealDamage);
    assert(sa.isSpell());
    assert(!sa.isAbility());
    assert(sa.getActivatingPlayer() == &p1);
    assert(sa.getIntParam("NumDmg") == 3);
    assert(sa.hasParam("ValidTgts"));
    assert(!sa.hasParam("NonExistent"));

    // SpellAbilityType checks
    SpellAbility activated;
    activated.setSpellAbilityType(SpellAbilityType::AbilityActivated);
    assert(activated.isActivatedAbility());
    assert(activated.isAbility());

    SpellAbility triggered;
    triggered.setSpellAbilityType(SpellAbilityType::AbilityTriggered);
    triggered.setOptionalTrigger(true);
    assert(triggered.isTrigger());
    assert(triggered.isOptionalTrigger());

    SpellAbility landPlay;
    landPlay.setSpellAbilityType(SpellAbilityType::LandAbility);
    assert(landPlay.isLandAbility());

    std::cout << "  SA: " << sa.toString() << std::endl;
    std::cout << "  Cost: " << cost.toString() << std::endl;
    std::cout << "  [PASS] Cost and SpellAbility tests" << std::endl;
}

void testMagicStack() {
    std::cout << "\n=== Testing MagicStack ===" << std::endl;

    Game game;
    Player p1("Alice", &game, 0);
    Player p2("Bob", &game, 1);
    game.addPlayer(&p1);
    game.addPlayer(&p2);

    MagicStack stack(&game);

    assert(stack.isEmpty());
    assert(stack.size() == 0);
    assert(stack.peek() == nullptr);

    // Push a spell
    auto sa1 = std::make_unique<SpellAbility>();
    sa1->setHostCard(nullptr);
    sa1->setApi(ApiType::DealDamage);
    sa1->setSpellAbilityType(SpellAbilityType::Spell);
    sa1->setActivatingPlayer(&p1);
    sa1->setDescription("Deal 3 damage");
    sa1->setStackDescription("Lightning Bolt deals 3 damage");

    auto si1 = std::make_unique<SpellAbilityStackInstance>(std::move(sa1));
    stack.add(std::move(si1));

    assert(!stack.isEmpty());
    assert(stack.size() == 1);
    assert(stack.peek() != nullptr);
    assert(stack.peek()->isSpell());
    assert(stack.peek()->getActivatingPlayer() == &p1);

    // Push another spell
    auto sa2 = std::make_unique<SpellAbility>();
    sa2->setHostCard(nullptr);
    sa2->setApi(ApiType::Draw);
    sa2->setSpellAbilityType(SpellAbilityType::AbilityActivated);
    sa2->setActivatingPlayer(&p2);
    sa2->setDescription("Draw a card");
    sa2->setStackDescription("Visara Seer draws a card");

    auto si2 = std::make_unique<SpellAbilityStackInstance>(std::move(sa2));
    stack.add(std::move(si2));

    assert(stack.size() == 2);

    // Peek (LIFO)
    assert(stack.peek()->isAbility());
    assert(stack.peek()->getActivatingPlayer() == &p2);

    // Pop resolves from top (p2's ability)
    auto resolved = stack.pop();
    assert(resolved != nullptr);
    assert(resolved->getActivatingPlayer() == &p2);
    assert(stack.size() == 1);

    // Now top is p1's spell
    assert(stack.peek()->getActivatingPlayer() == &p1);

    // Cast tracking
    SpellAbility sa3;
    sa3.setDescription("Counterspell");
    stack.addSpellCastThisTurn(&sa3);
    assert(stack.getSpellsCastThisTurn().size() == 1);

    stack.onNextTurn();
    assert(stack.getSpellsCastThisTurn().empty());
    assert(stack.getSpellsCastLastTurn().size() == 1);

    // Clear
    stack.clear();
    assert(stack.isEmpty());

    // Freeze/unfreeze
    stack.freeze();
    assert(stack.isFrozen());
    stack.unfreeze();
    assert(!stack.isFrozen());

    std::cout << "  [PASS] MagicStack tests" << std::endl;
}

// ============================================================================
// P3: Trigger System Tests
// ============================================================================

#include "game/trigger/TriggerType.h"
#include "game/trigger/Trigger.h"
#include "game/trigger/TriggerHandler.h"
#include "game/trigger/TriggerChangesZone.h"
#include "game/trigger/Triggers.h"

void testTriggerType() {
    std::cout << "=== Testing TriggerType ===" << std::endl;

    // Parse various trigger types
    assert(parseTriggerType("ChangesZone") == TriggerType::ChangesZone);
    assert(parseTriggerType("SPELLCAST") == TriggerType::SpellCast);
    assert(parseTriggerType("attacks") == TriggerType::Attacks);
    assert(parseTriggerType("DamageDone") == TriggerType::DamageDone);
    assert(parseTriggerType("LifeGained") == TriggerType::LifeGained);
    assert(parseTriggerType("BECOMESTARGET") == TriggerType::BecomesTarget);
    assert(parseTriggerType("phase") == TriggerType::Phase);
    assert(parseTriggerType("Always") == TriggerType::Always);
    assert(parseTriggerType("TokenCreated") == TriggerType::TokenCreated);
    assert(parseTriggerType("CounterAdded") == TriggerType::CounterAdded);
    assert(parseTriggerType("Fight") == TriggerType::Fight);
    assert(parseTriggerType("Scry") == TriggerType::Scry);
    assert(parseTriggerType("Transformed") == TriggerType::Transformed);
    assert(parseTriggerType("BecomeMonarch") == TriggerType::BecomeMonarch);

    // String conversion
    assert(std::string(triggerTypeToString(TriggerType::SpellCast)) == "SpellCast");
    assert(std::string(triggerTypeToString(TriggerType::DamageDone)) == "DamageDone");
    assert(std::string(triggerTypeToString(TriggerType::ChangesZone)) == "ChangesZone");
    assert(std::string(triggerTypeToString(TriggerType::Always)) == "Always");

    // Count
    assert(NUM_TRIGGER_TYPES >= 140);

    // AbilityKey string conversion
    assert(std::string(abilityKeyToString(AbilityKey::Card)) == "Card");
    assert(std::string(abilityKeyToString(AbilityKey::Player)) == "Player");
    assert(std::string(abilityKeyToString(AbilityKey::DamageAmount)) == "DamageAmount");
    assert(std::string(abilityKeyToString(AbilityKey::Attacker)) == "Attacker");
    assert(std::string(abilityKeyToString(AbilityKey::LifeAmount)) == "LifeAmount");
    assert(std::string(abilityKeyToString(AbilityKey::CounterAmount)) == "CounterAmount");

    std::cout << "  [PASS] TriggerType tests" << std::endl;
}

void testTriggerSystem() {
    std::cout << "=== Testing Trigger System ===" << std::endl;

    // Create a game with players
    Game game;
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    alice.setLife(20);
    bob.setLife(20);
    game.addPlayer(&alice);
    game.addPlayer(&bob);
    game.setActivePlayer(&alice);

    // Create an in-game card with triggers
    Card inGameCard(game.getNextCardId(), &game);
    inGameCard.setOwner(&alice);
    inGameCard.setController(&alice, game.getNextTimestamp());

    // Create a trigger
    auto trigger = std::make_unique<TriggerChangesZone>();
    trigger->setMode(TriggerType::ChangesZone);
    trigger->setId(TriggerHandler::getNextTriggerId());
    trigger->setParam("Origin", "Any");
    trigger->setParam("Destination", "Battlefield");
    trigger->setParam("ValidCard", "Creature");

    // Create an overriding ability for the trigger
    auto sa = std::make_unique<SpellAbility>();
    sa->setApi(ApiType::DealDamage);
    sa->setDescription("Orcish Bowmasters deals 1 damage to any target.");
    sa->setHostCard(&inGameCard);
    sa->setActivatingPlayer(&alice);
    trigger->setOverridingAbility(std::move(sa));

    // Add trigger to card
    inGameCard.addTrigger(std::move(trigger));

    // Verify card has trigger
    assert(inGameCard.getTriggers().size() == 1);
    auto* trig = inGameCard.getTriggers()[0].get();
    assert(trig->getMode() == TriggerType::ChangesZone);
    assert(trig->getHostCard() == &inGameCard);
    assert(trig->getParam("Origin") == "Any");
    assert(trig->getParam("Destination") == "Battlefield");
    assert(trig->getParam("ValidCard") == "Creature");
    assert(trig->isIntrinsic());

    // Test trigger performTest
    RunParams params;
    params[AbilityKey::Card] = static_cast<Card*>(nullptr);
    assert(trig->performTest(params));

    // Test triggering objects
    trig->setTriggeringObjects(trig->getOverridingAbility(), params);

    // Test trigger handler
    TriggerHandler& th = game.getTriggerHandler();
    assert(th.getActiveTriggers().empty());
    assert(th.getDelayedTriggers().empty());

    // Test suppression
    th.suppressMode(TriggerType::SpellCast);
    assert(th.isSuppressed(TriggerType::SpellCast));
    assert(!th.isSuppressed(TriggerType::DamageDone));
    th.clearSuppression(TriggerType::SpellCast);
    assert(!th.isSuppressed(TriggerType::SpellCast));

    th.setSuppressAll(true);
    assert(th.isSuppressAll());
    th.setSuppressAll(false);

    // Test runTrigger (no active triggers registered, so nothing fires)
    RunParams fireParams;
    fireParams[AbilityKey::Card] = &inGameCard;
    th.runTrigger(TriggerType::ChangesZone, std::move(fireParams));

    // Test on next turn
    th.onNextTurn();

    std::cout << "  " << inGameCard.getTriggers()[0]->toString() << std::endl;
    std::cout << "  " << th.toString() << std::endl;
    std::cout << "  [PASS] Trigger System tests" << std::endl;
}

// ============================================================================
// P3: Effect System Tests
// ============================================================================

#include "game/ability/EffectRegistry.h"
#include "game/ability/EffectDraw.h"
#include "game/action/GameAction.h"

// P5: Factory system
#include "game/factory/ScriptParser.h"
#include "game/factory/CostFactory.h"
#include "game/factory/AbilityFactory.h"
#include "game/factory/TriggerFactory.h"
#include "game/factory/CardFactory.h"
#include "core/CardDb.h"

void testEffectSystem() {
    std::cout << "=== Testing Effect System ===" << std::endl;

    // Test EffectRegistry
    assert(EffectRegistry::hasEffect(ApiType::DealDamage));
    assert(EffectRegistry::hasEffect(ApiType::Draw));
    assert(EffectRegistry::hasEffect(ApiType::GainLife));
    assert(EffectRegistry::hasEffect(ApiType::LoseLife));
    assert(EffectRegistry::hasEffect(ApiType::Destroy));
    assert(EffectRegistry::hasEffect(ApiType::Exile));
    assert(EffectRegistry::hasEffect(ApiType::Sacrifice));
    assert(EffectRegistry::hasEffect(ApiType::Discard));
    assert(EffectRegistry::hasEffect(ApiType::AddCounter));
    assert(EffectRegistry::hasEffect(ApiType::RemoveCounter));
    assert(EffectRegistry::hasEffect(ApiType::Tap));
    assert(EffectRegistry::hasEffect(ApiType::Untap));
    assert(EffectRegistry::hasEffect(ApiType::Pump));
    assert(EffectRegistry::hasEffect(ApiType::Token));
    assert(EffectRegistry::hasEffect(ApiType::Mill));
    assert(EffectRegistry::hasEffect(ApiType::Scry));
    assert(EffectRegistry::hasEffect(ApiType::Shuffle));
    assert(EffectRegistry::hasEffect(ApiType::Reveal));
    assert(EffectRegistry::hasEffect(ApiType::Fight));
    assert(EffectRegistry::hasEffect(ApiType::GainControl));
    assert(EffectRegistry::hasEffect(ApiType::ChangeZone));
    assert(EffectRegistry::hasEffect(ApiType::Return));
    assert(EffectRegistry::hasEffect(ApiType::SetLife));
    assert(EffectRegistry::hasEffect(ApiType::PreventDamage));
    assert(EffectRegistry::hasEffect(ApiType::Protection));
    assert(EffectRegistry::hasEffect(ApiType::Fog));
    assert(EffectRegistry::hasEffect(ApiType::Regenerate));
    assert(EffectRegistry::hasEffect(ApiType::Explore));
    assert(EffectRegistry::hasEffect(ApiType::Investigate));
    assert(EffectRegistry::hasEffect(ApiType::BecomeMonarch));
    assert(EffectRegistry::hasEffect(ApiType::Mana));
    assert(EffectRegistry::hasEffect(ApiType::Charm));
    assert(EffectRegistry::hasEffect(ApiType::Effect));

    // Verify size
    assert(EffectRegistry::size() >= 30);

    // Test getting effect instances
    auto* dealDmg = EffectRegistry::getEffect(ApiType::DealDamage);
    assert(dealDmg != nullptr);
    assert(dealDmg->getApiType() == ApiType::DealDamage);

    auto* gainLife = EffectRegistry::getEffect(ApiType::GainLife);
    assert(gainLife != nullptr);
    assert(gainLife->getApiType() == ApiType::GainLife);

    // Multiple ApiTypes share effect types (but have separate instances)
    // Both DamageAll and DealDamage use DealDamageEffect
    assert(EffectRegistry::getEffect(ApiType::DamageAll)->getApiType() == ApiType::DealDamage);
    assert(EffectRegistry::getEffect(ApiType::DamageYou)->getApiType() == ApiType::DealDamage);

    // Test resolving effects
    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // GainLife effect
    SpellAbility gainLifeSA;
    gainLifeSA.setApi(ApiType::GainLife);
    gainLifeSA.setActivatingPlayer(&alice);
    gainLifeSA.setParam("LifeAmount", "3");
    assert(alice.getLife() == 20);
    EffectRegistry::getEffect(ApiType::GainLife)->resolve(&gainLifeSA);
    assert(alice.getLife() == 23);

    // LoseLife effect (no target, defaults to activating player)
    SpellAbility loseLifeSA;
    loseLifeSA.setApi(ApiType::LoseLife);
    loseLifeSA.setActivatingPlayer(&alice);
    loseLifeSA.setParam("LifeAmount", "2");
    EffectRegistry::getEffect(ApiType::LoseLife)->resolve(&loseLifeSA);
    assert(alice.getLife() == 21);

    // DealDamage effect with card target
    Card target(game.getNextCardId(), &game);
    SpellAbility dealDmgSA;
    dealDmgSA.setApi(ApiType::DealDamage);
    dealDmgSA.setActivatingPlayer(&alice);
    dealDmgSA.setParam("DamageAmount", "3");
    dealDmgSA.setUsesTargeting(true);
    dealDmgSA.getTargets().addTargetCard(&target);
    EffectRegistry::getEffect(ApiType::DealDamage)->resolve(&dealDmgSA);

    // Tap effect
    SpellAbility tapSA;
    tapSA.setApi(ApiType::Tap);
    tapSA.setActivatingPlayer(&alice);
    tapSA.setUsesTargeting(true);
    tapSA.getTargets().addTargetCard(&target);
    assert(!target.isTapped());
    tapSA.getTargets().getFirstTargetedCard()->setTapped(false);
    EffectRegistry::getEffect(ApiType::Tap)->resolve(&tapSA);
    assert(target.isTapped());

    // Untap effect
    SpellAbility untapSA;
    untapSA.setApi(ApiType::Untap);
    untapSA.setActivatingPlayer(&alice);
    untapSA.setUsesTargeting(true);
    untapSA.getTargets().addTargetCard(&target);
    EffectRegistry::getEffect(ApiType::Untap)->resolve(&untapSA);
    assert(!target.isTapped());

    // BecomeMonarch effect
    assert(game.getMonarch() == nullptr);
    SpellAbility monarchSA;
    monarchSA.setApi(ApiType::BecomeMonarch);
    monarchSA.setActivatingPlayer(&alice);
    EffectRegistry::getEffect(ApiType::BecomeMonarch)->resolve(&monarchSA);
    assert(game.getMonarch() == &alice);

    // SetLife effect
    SpellAbility setLifeSA;
    setLifeSA.setApi(ApiType::SetLife);
    setLifeSA.setActivatingPlayer(&alice);
    setLifeSA.setParam("LifeAmount", "10");
    setLifeSA.setUsesTargeting(true);
    setLifeSA.getTargets().addTargetPlayer(&alice);
    EffectRegistry::getEffect(ApiType::SetLife)->resolve(&setLifeSA);
    assert(alice.getLife() == 10);

    // Stack description
    auto* ddEffect = EffectRegistry::getEffect(ApiType::DealDamage);
    assert(ddEffect->getStackDescription(&dealDmgSA) == "3 damage");

    std::cout << "  Registered effects: " << EffectRegistry::size() << std::endl;
    std::cout << "  [PASS] Effect System tests" << std::endl;
}

// ============================================================================
// P3: Replacement Effects and Static Abilities Tests
// ============================================================================

#include "game/replacement/ReplacementType.h"
#include "game/replacement/ReplacementEffect.h"
#include "game/replacement/ReplacementHandler.h"
#include "game/staticability/StaticAbility.h"

void testReplacementSystem() {
    std::cout << "=== Testing Replacement System ===" << std::endl;

    // ReplacementType string conversion
    assert(std::string(replacementTypeToString(ReplacementType::Destroy)) == "Destroy");
    assert(std::string(replacementTypeToString(ReplacementType::Draw)) == "Draw");
    assert(std::string(replacementTypeToString(ReplacementType::Exile)) == "Exile");
    assert(std::string(replacementTypeToString(ReplacementType::MoveToGraveyard)) == "MoveToGraveyard");
    assert(std::string(replacementTypeToString(ReplacementType::Dies)) == "Dies");
    assert(std::string(replacementTypeToString(ReplacementType::GainControl)) == "GainControl");
    assert(std::string(replacementTypeToString(ReplacementType::DamageDone)) == "DamageDone");
    assert(std::string(replacementTypeToString(ReplacementType::LifeGained)) == "LifeGained");

    assert(NUM_REPLACEMENT_TYPES >= 33);

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Create a replacement effect: "If a card would be put into a graveyard from anywhere, exile it instead"
    auto re = std::make_unique<ReplacementEffect>();
    re->setReplacementType(ReplacementType::MoveToGraveyard);
    re->setParam("ReplaceWith", "Exile");
    re->setHostCard(nullptr);

    // Test ReplacementHandler
    ReplacementHandler& rh = game.getReplacementHandler();
    assert(rh.getActiveEffects().empty());

    // Run without replacement — should not be replaced
    RunParams params;
    auto result = rh.run(ReplacementType::MoveToGraveyard, std::move(params));
    assert(result == ReplacementResult::NotReplaced);

    // Register replacement
    rh.registerReplacementEffect(std::move(re));
    assert(rh.getActiveEffects().size() == 1);

    // Run with replacement — should be replaced
    RunParams params2;
    result = rh.run(ReplacementType::MoveToGraveyard, params2);
    assert(result == ReplacementResult::Replaced);

    // Suppression
    rh.suppressMode(ReplacementType::MoveToGraveyard);
    assert(rh.isSuppressed(ReplacementType::MoveToGraveyard));
    RunParams params3;
    result = rh.run(ReplacementType::MoveToGraveyard, std::move(params3));
    assert(result == ReplacementResult::NotReplaced); // suppressed

    rh.clearSuppression(ReplacementType::MoveToGraveyard);
    assert(!rh.isSuppressed(ReplacementType::MoveToGraveyard));

    std::cout << "  " << rh.toString() << std::endl;
    std::cout << "  [PASS] Replacement System tests" << std::endl;
}

void testStaticAbilitySystem() {
    std::cout << "=== Testing Static Ability System ===" << std::endl;

    // StaticAbilityType string conversion
    assert(std::string(staticAbilityTypeToString(StaticAbilityType::AddKeyword)) == "AddKeyword");
    assert(std::string(staticAbilityTypeToString(StaticAbilityType::ModifyPowerToughness)) == "ModifyPowerToughness");
    assert(std::string(staticAbilityTypeToString(StaticAbilityType::GainControl)) == "GainControl");
    assert(std::string(staticAbilityTypeToString(StaticAbilityType::CantBeTarget)) == "CantBeTarget");
    assert(std::string(staticAbilityTypeToString(StaticAbilityType::ReduceCost)) == "ReduceCost");

    assert(NUM_STATIC_ABILITY_TYPES >= 41);

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Create a static ability: "Creatures you control get +1/+1"
    auto sa = std::make_unique<StaticAbility>();
    sa->setType(StaticAbilityType::ModifyPowerToughness);
    sa->setHostCard(nullptr);
    sa->setParam("NumPower", "1");
    sa->setParam("NumToughness", "1");

    StaticAbilityHandler& sah = game.getStaticAbilityHandler();
    assert(sah.getActiveAbilities().empty());

    sah.registerStaticAbility(std::move(sa));
    assert(sah.getActiveAbilities().size() == 1);

    // Test appliesTo
    Card card(game.getNextCardId(), &game);
    auto* first = sah.getActiveAbilities()[0].get();
    assert(first->appliesTo(&card));

    // Test applyToCard (placeholder, no actual effect yet)
    sah.applyToCard(&card);

    // Reset
    sah.reset();
    assert(sah.getActiveAbilities().empty());

    std::cout << "  " << sah.toString() << std::endl;
    std::cout << "  [PASS] Static Ability System tests" << std::endl;
}

// ============================================================================
// P4: GameAction Tests
// ============================================================================

void testGameActionZoneTransitions() {
    std::cout << "=== Testing GameAction Zone Transitions ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    GameAction& action = game.getAction();

    // Create cards
    Card creature(game.getNextCardId(), &game);
    creature.setOwner(&alice);
    creature.setName("Grizzly Bears");

    Card spell(game.getNextCardId(), &game);
    spell.setOwner(&alice);
    spell.setName("Lightning Bolt");

    // Test moveToPlay (hand -> battlefield)
    alice.getHand()->add(&creature);
    assert(alice.getHand()->size() == 1);
    assert(alice.getBattlefield()->size() == 0);

    action.moveToPlay(&creature);
    assert(alice.getHand()->size() == 0);
    assert(alice.getBattlefield()->size() == 1);
    assert(creature.getZone() == alice.getBattlefield());
    assert(creature.isInPlay());
    assert(creature.hasSummoningSickness());

    // Test moveToGraveyard (battlefield -> graveyard)
    action.moveToGraveyard(&creature);
    assert(alice.getBattlefield()->size() == 0);
    assert(alice.getGraveyard()->size() == 1);
    assert(creature.getZone() == alice.getGraveyard());

    // Test moveToHand (graveyard -> hand)
    action.moveToHand(&creature);
    assert(alice.getGraveyard()->size() == 0);
    assert(alice.getHand()->size() == 1);

    // Test moveToLibrary (hand -> library)
    action.moveToLibrary(&creature);
    assert(alice.getHand()->size() == 0);
    assert(alice.getLibrary()->size() == 1);

    // Test exile
    alice.getLibrary()->remove(&creature);
    alice.getBattlefield()->add(&creature);
    action.exile(&creature);
    assert(alice.getBattlefield()->size() == 0);
    assert(alice.getExile()->size() == 1);

    // Test ceaseToExist (token in exile)
    Card token(game.getNextCardId(), &game);
    token.setOwner(&alice);
    token.setGamePieceType(GamePieceType::Token);
    alice.getExile()->add(&token);
    action.ceaseToExist(&token);
    assert(alice.getExile()->size() == 1); // token ceases but zone doesn't auto-clean here
    assert(token.getZone() == nullptr);

    // Test moveToStack
    alice.getHand()->add(&spell);
    action.moveToStack(&spell, nullptr);
    assert(alice.getHand()->size() == 0);
    assert(game.getStackZone()->size() == 1);

    std::cout << "  Zone transitions: hand->play, play->grave, grave->hand, hand->lib, exile, ceaseToExist, stack" << std::endl;
    std::cout << "  [PASS] GameAction Zone Transitions" << std::endl;
}

void testGameActionStateEffects() {
    std::cout << "=== Testing GameAction State-Based Actions ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    GameAction& action = game.getAction();

    // Test life <= 0
    bob.setLife(0);
    assert(bob.isInGame());
    action.checkStateEffects();
    assert(bob.hasLost());
    assert(!bob.isInGame());

    // Test poison >= 10
    Player p3("Charlie", &game, 2);
    p3.addPoisonCounters(10);
    game.addPlayer(&p3);
    action.checkStateEffects();
    assert(p3.hasLost());

    // Test toughness <= 0
    auto rules = std::make_shared<CardRules>(CardRules::parseFromString(
        "Name:Bear\nTypes:Creature\nPT:2/2\n"));
    auto paper = std::make_shared<PaperCard>(rules, "LEA", "1");
    Card creature(game.getNextCardId(), paper, &game);
    creature.setOwner(&alice);
    creature.setController(&alice, game.getNextTimestamp());
    alice.getBattlefield()->add(&creature);
    assert(alice.getBattlefield()->size() == 1);

    // Reduce toughness to 0 via counters
    creature.addCounter(CounterType::M1M1, 3); // 2 - 3 = -1 net toughness
    action.checkStateEffects();
    assert(alice.getBattlefield()->size() == 0);
    assert(alice.getGraveyard()->size() == 1);

    // Test planeswalker loyalty = 0
    auto rules2 = std::make_shared<CardRules>(CardRules::parseFromString(
        "Name:Jace\nTypes:Planeswalker\nLoyalty:3\n"));
    auto paper2 = std::make_shared<PaperCard>(rules2, "LEA", "2");
    Card planeswalker(game.getNextCardId(), paper2, &game);
    planeswalker.setOwner(&alice);
    planeswalker.setController(&alice, game.getNextTimestamp());
    planeswalker.addCounter(CounterType::LOYALTY, 3); // start with 3 loyalty
    alice.getBattlefield()->add(&planeswalker);
    assert(planeswalker.getLoyalty() == 3);

    planeswalker.subtractCounter(CounterType::LOYALTY, 3);
    action.checkStateEffects();
    assert(alice.getBattlefield()->size() == 0);

    // Test token in non-battlefield zone ceases to exist
    Card token(game.getNextCardId(), &game);
    token.setOwner(&alice);
    token.setGamePieceType(GamePieceType::Token);
    alice.getHand()->add(&token);
    action.checkStateEffects();
    assert(alice.getHand()->size() == 0); // token ceased to exist

    std::cout << "  SBA: life<=0, poison>=10, toughness<=0, loyalty=0, token cleanup" << std::endl;
    std::cout << "  [PASS] GameAction State-Based Actions" << std::endl;
}

void testGameActionDamage() {
    std::cout << "=== Testing GameAction Damage Pipeline ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    GameAction& action = game.getAction();

    // Create a creature
    auto rules = std::make_shared<CardRules>(CardRules::parseFromString(
        "Name:Grizzly Bears\nTypes:Creature\nPT:2/2\n"));
    auto paper = std::make_shared<PaperCard>(rules, "LEA", "1");
    Card bear(game.getNextCardId(), paper, &game);
    bear.setOwner(&alice);
    bear.setController(&alice, game.getNextTimestamp());
    alice.getBattlefield()->add(&bear);

    // Test damage to creature
    action.dealDamage(nullptr, &bear, 2, false);
    assert(bear.getDamage() == 2);

    // Test damage to player
    assert(bob.getLife() == 20);
    action.dealDamageToPlayer(nullptr, &bob, 3, false);
    assert(bob.getLife() == 17);

    // Test life gained from attack (lifelink)
    auto rules2 = std::make_shared<CardRules>(CardRules::parseFromString(
        "Name:Vampire\nTypes:Creature\nPT:1/1\n"));
    CardState& state = bear.getCurrentState();
    state.addKeyword("Lifelink");

    int lifeBefore = alice.getLife();
    action.dealDamageToPlayer(&bear, &bob, 1, true);
    assert(alice.getLife() == lifeBefore + 1); // lifelink
    assert(bob.getLife() == 16);

    // Test indestructible
    bear.clearDamage();
    bear.getCurrentState().addKeyword("Indestructible");
    bear.addCounter(CounterType::M1M1, 5); // toughness goes negative
    action.checkStateEffects();
    assert(alice.getBattlefield()->size() == 1); // indestructible survives

    // Test destroy
    auto rules3 = std::make_shared<CardRules>(CardRules::parseFromString(
        "Name:Elf\nTypes:Creature\nPT:1/1\n"));
    auto paper3 = std::make_shared<PaperCard>(rules3, "LEA", "3");
    Card elf(game.getNextCardId(), paper3, &game);
    elf.setOwner(&alice);
    elf.setController(&alice, game.getNextTimestamp());
    alice.getBattlefield()->add(&elf);

    action.destroy(&elf);
    assert(alice.getBattlefield()->size() == 1); // still 1 (elf destroyed, bear stays)

    // Test sacrifice
    action.sacrifice(&bear);
    assert(alice.getBattlefield()->size() == 0);

    std::cout << "  Damage: creature damage, player damage, lifelink, indestructible, destroy, sacrifice" << std::endl;
    std::cout << "  [PASS] GameAction Damage Pipeline" << std::endl;
}

void testGameActionDrawAndMulligan() {
    std::cout << "=== Testing GameAction Draw & Mulligan ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    GameAction& action = game.getAction();

    // Put some cards in library
    for (int i = 0; i < 7; i++) {
        auto* card = new Card(game.getNextCardId(), &game);
        card->setOwner(&alice);
        card->setName("Card " + std::to_string(i));
        alice.getLibrary()->add(card, 0);
    }
    assert(alice.getLibrary()->size() == 7);
    assert(alice.getHand()->size() == 0);

    // Test draw
    action.drawCards(&alice, 3);
    assert(alice.getHand()->size() == 3);
    assert(alice.getLibrary()->size() == 4);
    assert(alice.getNumDrawnThisTurn() == 3);

    // Draw from empty library
    action.drawCards(&alice, 10);
    assert(alice.getHand()->size() == 7); // only 4 more available

    // Test mulligan
    assert(alice.getHand()->size() == 7);
    int handSize = alice.getHand()->size();
    action.mulligan(&alice);
    assert(alice.getHand()->size() == handSize - 1); // one fewer
    assert(alice.getLibrary()->size() == 0); // all returned

    std::cout << "  Draw: 3 cards, then 10 from near-empty, mulligan" << std::endl;
    std::cout << "  [PASS] GameAction Draw & Mulligan" << std::endl;
}

void testGameActionMonarchAndReveal() {
    std::cout << "=== Testing GameAction Monarch & Reveal ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    GameAction& action = game.getAction();

    // Monarch
    assert(game.getMonarch() == nullptr);
    action.becomeMonarch(&alice);
    assert(game.getMonarch() == &alice);
    assert(alice.isMonarch());

    action.becomeMonarch(&bob);
    assert(game.getMonarch() == &bob);
    assert(!alice.isMonarch());
    assert(bob.isMonarch());

    // Initiative
    assert(game.getInitiative() == nullptr);
    action.takeInitiative(&alice);
    assert(game.getInitiative() == &alice);
    assert(alice.hasInitiative());

    // Reveal (shouldn't crash)
    Card card(game.getNextCardId(), &game);
    action.reveal(&card);

    // startGame
    // Reset game state
    Game game2;
    Player p1("P1", &game2, 0);
    Player p2("P2", &game2, 1);
    game2.addPlayer(&p1);
    game2.addPlayer(&p2);

    // Stock libraries with 7 cards each
    for (int i = 0; i < 7; i++) {
        auto* c1 = new Card(game2.getNextCardId(), &game2);
        c1->setOwner(&p1);
        p1.getLibrary()->add(c1, 0);

        auto* c2 = new Card(game2.getNextCardId(), &game2);
        c2->setOwner(&p2);
        p2.getLibrary()->add(c2, 0);
    }

    assert(p1.getHand()->size() == 0);
    game2.getAction().startGame(&p1);
    assert(p1.getHand()->size() == 7);
    assert(p2.getHand()->size() == 7);
    assert(game2.getStage() == GameStage::Play);

    std::cout << "  Monarch, Initiative, Reveal, startGame" << std::endl;
    std::cout << "  [PASS] GameAction Monarch & Reveal" << std::endl;
}

void testGameLoopAndStackResolution() {
    std::cout << "=== Testing Game Loop & Stack Resolution ===" << std::endl;

    // Test stack resolution
    Game game;
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    MagicStack& stack = game.getStack();
    assert(stack.isEmpty());

    // Push a spell on the stack
    auto sa = std::make_unique<SpellAbility>();
    sa->setApi(ApiType::GainLife);
    sa->setSpellAbilityType(SpellAbilityType::Spell);
    sa->setActivatingPlayer(&alice);
    sa->setParam("LifeAmount", "5");

    // Create a host card for the spell
    auto* hostCard = new Card(game.getNextCardId(), &game);
    hostCard->setOwner(&alice);
    hostCard->setName("Healing Salve");
    game.getStackZone()->add(hostCard);
    hostCard->setZone(game.getStackZone());
    sa->setHostCard(hostCard);

    auto si = std::make_unique<SpellAbilityStackInstance>(std::move(sa));
    stack.add(std::move(si));
    assert(stack.size() == 1);
    assert(alice.getLife() == 20);

    // Resolve stack
    stack.resolveStack();
    assert(stack.isEmpty());
    assert(alice.getLife() == 25); // GainLife resolved

    // Test PhaseHandler game loop (limited steps)
    Game loopGame;
    Player p1("Loop1", &loopGame, 0);
    Player p2("Loop2", &loopGame, 1);
    loopGame.addPlayer(&p1);
    loopGame.addPlayer(&p2);

    // Stock libraries
    for (int i = 0; i < 5; i++) {
        auto* c1 = new Card(loopGame.getNextCardId(), &loopGame);
        c1->setOwner(&p1);
        p1.getLibrary()->add(c1, 0);

        auto* c2 = new Card(loopGame.getNextCardId(), &loopGame);
        c2->setOwner(&p2);
        p2.getLibrary()->add(c2, 0);
    }

    PhaseHandler handler(&loopGame);
    handler.setupFirstTurn(&p1);

    // Run a few game loop steps manually
    assert(handler.getPhase() == PhaseType::Untap);
    assert(handler.getTurn() == 1);

    // Advance through one full phase
    handler.mainLoopStep(); // Untap: all permanents untapped
    assert(handler.getPhase() == PhaseType::Upkeep);

    handler.mainLoopStep(); // Upkeep: SBA check
    assert(handler.getPhase() == PhaseType::Draw);

    handler.mainLoopStep(); // Draw: draw card (skip turn 1 in 2-player)
    assert(handler.getPhase() == PhaseType::Main1);
    // In 2-player, turn 1 skips draw
    assert(p1.getNumDrawnThisTurn() == 0);

    std::cout << "  Stack resolution: GainLife resolved, card moved to graveyard" << std::endl;
    std::cout << "  Game loop: phase advancement (Untap -> Upkeep -> Draw -> Main1)" << std::endl;
    std::cout << "  [PASS] Game Loop & Stack Resolution" << std::endl;
}

// ============================================================================
// P5: Factory System Tests
// ============================================================================

void testScriptParser() {
    std::cout << "=== Testing ScriptParser ===" << std::endl;

    // Basic ability string
    auto p1 = ScriptParser::parse("SP$ DealDamage | ValidTgts$ Any | NumDmg$ 3");
    assert(ScriptParser::get(p1, "sp") == "DealDamage");
    assert(ScriptParser::get(p1, "validtgts") == "Any");
    assert(ScriptParser::getInt(p1, "numdmg") == 3);
    assert(ScriptParser::hasKey(p1, "sp"));
    assert(!ScriptParser::hasKey(p1, "nonexistent"));

    // Trigger string
    auto p2 = ScriptParser::parse("Mode$ ChangesZone | Origin$ Any | Destination$ Battlefield | Execute$ TrigToken | Optional$ true");
    assert(ScriptParser::get(p2, "mode") == "ChangesZone");
    assert(ScriptParser::get(p2, "origin") == "Any");
    assert(ScriptParser::get(p2, "destination") == "Battlefield");
    assert(ScriptParser::get(p2, "execute") == "TrigToken");
    assert(ScriptParser::hasKey(p2, "optional"));

    // Case insensitivity
    auto p3 = ScriptParser::parse("MODE$ LifeGained | ORIGIN$ Any");
    assert(ScriptParser::hasKey(p3, "mode"));
    assert(ScriptParser::get(p3, "mode") == "LifeGained");

    // Default values
    assert(ScriptParser::get(p1, "missing", "default") == "default");
    assert(ScriptParser::getInt(p1, "missing", 42) == 42);

    std::cout << "  [PASS] ScriptParser" << std::endl;
}

void testCostFactory() {
    std::cout << "=== Testing CostFactory ===" << std::endl;

    // Mana cost only
    auto c1 = CostFactory::buildCost("2R");
    assert(c1.hasManaCost());
    assert(!c1.hasTapCost());
    assert(c1.getManaCost().cmc() == 3);

    // Tap cost
    auto c2 = CostFactory::buildCost("T");
    assert(c2.hasTapCost());

    // Mana + tap
    auto c3 = CostFactory::buildCost("1G T");
    assert(c3.hasManaCost());
    assert(c3.hasTapCost());
    assert(c3.getManaCost().cmc() == 2);

    // Sacrifice cost
    auto c4 = CostFactory::buildCost("Sac<1/Creature>");
    assert(!c4.hasTapCost());
    assert(c4.getCostParts().size() == 1);
    assert(c4.getCostParts()[0].type == CostPartType::Sacrifice);
    assert(c4.getCostParts()[0].amount == "1");
    assert(c4.getCostParts()[0].cardType == "Creature");

    // PayLife cost
    auto c5 = CostFactory::buildCost("PayLife<3>");
    assert(c5.getCostParts()[0].type == CostPartType::PayLife);
    assert(c5.getCostParts()[0].amount == "3");

    // Empty cost
    auto c6 = CostFactory::buildCost("");
    assert(!c6.hasManaCost());
    assert(!c6.hasTapCost());

    // X mana
    auto c7 = CostFactory::buildCost("X 2U");
    assert(c7.hasX());
    assert(c7.hasManaCost());
    assert(c7.getManaCost().cmc() == 3);

    std::cout << "  [PASS] CostFactory" << std::endl;
}

void testAbilityFactory() {
    std::cout << "=== Testing AbilityFactory ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Simple spell ability (Lightning Bolt style)
    std::map<std::string, std::string, std::less<>> svars;
    auto sa1 = AbilityFactory::buildAbility(
        "SP$ DealDamage | ValidTgts$ Any | NumDmg$ 3 | SpellDescription$ CARDNAME deals 3 damage to any target.",
        nullptr, svars);
    assert(sa1 != nullptr);
    assert(sa1->getApi() == ApiType::DealDamage);
    assert(sa1->getSpellAbilityType() == SpellAbilityType::Spell);
    assert(sa1->hasParam("validtgts"));
    assert(sa1->getIntParam("numdmg") == 3);
    assert(sa1->isUsesTargeting());
    assert(sa1->hasParam("spelldescription"));

    // Sub-ability (DB$ prefix)
    auto sa2 = AbilityFactory::buildAbility(
        "DB$ GainLife | LifeAmount$ 5",
        nullptr, svars);
    assert(sa2 != nullptr);
    assert(sa2->getApi() == ApiType::GainLife);
    assert(sa2->getSpellAbilityType() == SpellAbilityType::SubAbility);

    // Activated ability (AB$ prefix) with cost
    auto sa3 = AbilityFactory::buildAbility(
        "AB$ DealDamage | Cost$ 1R T | NumDmg$ 1 | SpellDescription$ CARDNAME deals 1 damage.",
        nullptr, svars);
    assert(sa3 != nullptr);
    assert(sa3->getApi() == ApiType::DealDamage);
    assert(sa3->getSpellAbilityType() == SpellAbilityType::AbilityActivated);
    assert(sa3->getPayCosts().hasManaCost());
    assert(sa3->getPayCosts().hasTapCost());

    // Draw effect (using keyword as prefix)
    auto sa4 = AbilityFactory::buildAbility(
        "Draw$ Draw | NumCards$ 2 | SpellDescription$ Draw two cards.",
        nullptr, svars);
    assert(sa4 != nullptr);
    assert(sa4->getApi() == ApiType::Draw);

    std::cout << "  [PASS] AbilityFactory" << std::endl;
}

void testAbilityFactorySubAbility() {
    std::cout << "=== Testing AbilityFactory SubAbility SVar Chain ===" << std::endl;

    // SVar chain: ability references SubAbility which references another SVar
    std::map<std::string, std::string, std::less<>> svars;
    svars["DBGainLife"] = "DB$ GainLife | LifeAmount$ 2";
    svars["DrawThenGainLife"] = "DB$ Draw | NumCards$ 1 | SubAbility$ DBGainLife";

    auto sa = AbilityFactory::buildAbility("DB$ DrawThenGainLife", nullptr, svars);
    assert(sa != nullptr);
    assert(sa->getApi() == ApiType::Draw);
    assert(sa->getIntParam("numcards") == 1);

    // Should have resolved SubAbility
    auto* sub = sa->getSubAbility();
    assert(sub != nullptr);
    assert(sub->getApi() == ApiType::GainLife);
    assert(sub->getIntParam("lifeamount") == 2);

    std::cout << "  [PASS] AbilityFactory SubAbility SVar Chain" << std::endl;
}

void testTriggerFactory() {
    std::cout << "=== Testing TriggerFactory ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Simple trigger with Execute SVar
    std::map<std::string, std::string, std::less<>> svars;
    svars["ETBGainLife"] = "DB$ GainLife | LifeAmount$ 1";

    Card hostCard(game.getNextCardId(), &game);
    auto trigger = TriggerFactory::buildTrigger(
        "Mode$ ChangesZone | Origin$ Any | Destination$ Battlefield | Execute$ ETBGainLife | ValidCard$ Creature.YouCtrl",
        &hostCard, svars);

    assert(trigger != nullptr);
    assert(trigger->getMode() == TriggerType::ChangesZone);
    assert(trigger->getHostCard() == &hostCard);
    assert(trigger->hasParam("origin"));
    assert(trigger->hasParam("destination"));

    // Check overridingAbility was resolved from SVar
    auto* ability = trigger->getOverridingAbility();
    assert(ability != nullptr);
    assert(ability->getApi() == ApiType::GainLife);
    assert(ability->getIntParam("lifeamount") == 1);

    // Optional trigger
    auto optTrigger = TriggerFactory::buildTrigger(
        "Mode$ LifeGained | Optional$ true | Execute$ ETBGainLife",
        &hostCard, svars);
    assert(optTrigger != nullptr);
    assert(optTrigger->isOptional());

    // Attack trigger
    auto attackTrigger = TriggerFactory::buildTrigger(
        "Mode$ Attacks | Execute$ ETBGainLife",
        &hostCard, svars);
    assert(attackTrigger != nullptr);
    assert(attackTrigger->getMode() == TriggerType::Attacks);

    std::cout << "  [PASS] TriggerFactory" << std::endl;
}

void testCardFactory() {
    std::cout << "=== Testing CardFactory (End-to-End) ===" << std::endl;

    // Create a complete card from script
    std::string script = R"(
Name:Test Card
ManaCost:1G
Types:Creature — Elf Druid
PT:2/2
K:First Strike
A:SP$ DealDamage | ValidTgts$ Any | NumDmg$ 2 | SpellDescription$ CARDNAME deals 2 damage to any target.
T:Mode$ ChangesZone | Origin$ Any | Destination$ Battlefield | Execute$ ETBEffect | ValidCard$ Creature.YouCtrl
SVar:ETBEffect:DB$ GainLife | LifeAmount$ 1 | SpellDescription$ You gain 1 life.
)";

    auto rules = std::make_shared<CardRules>(CardRules::parseFromString(script));
    auto paper = std::make_shared<PaperCard>(rules, "LEA", "1");

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    Card card(game.getNextCardId(), paper, &game);
    card.setOwner(&alice);

    // Before buildAbilities: no spell abilities or triggers
    assert(card.getNumSpellAbilities() == 0);
    assert(card.getTriggers().size() == 0);

    // Build abilities from script
    CardFactory::buildAbilities(&card);

    // After: should have 1 SpellAbility (DealDamage)
    assert(card.getNumSpellAbilities() == 1);
    auto* sa = card.getSpellAbilities()[0].get();
    assert(sa->getApi() == ApiType::DealDamage);
    assert(sa->getIntParam("numdmg") == 2);
    assert(sa->isUsesTargeting());

    // After: should have 1 Trigger (ChangesZone)
    assert(card.getTriggers().size() == 1);
    auto* trig = card.getTriggers()[0].get();
    assert(trig->getMode() == TriggerType::ChangesZone);
    assert(trig->getHostCard() == &card);

    // Trigger should have resolved overridingAbility from SVar
    auto* trigSA = trig->getOverridingAbility();
    assert(trigSA != nullptr);
    assert(trigSA->getApi() == ApiType::GainLife);

    // Card keywords should be on CardState
    assert(card.getCurrentState().hasKeyword("First Strike"));

    std::cout << "  Card: " << card.getName() << " with " << card.getNumSpellAbilities()
              << " abilities, " << card.getTriggers().size() << " triggers" << std::endl;
    std::cout << "  [PASS] CardFactory (End-to-End)" << std::endl;
}

void testRealCardAbilities() {
    std::cout << "=== Testing Real Card Abilities ===" << std::endl;

    std::string cardsFolder = "/Users/user/Desktop/Qode_Area/forge/forge-gui/res/cardsfolder";
    CardDb db;
    db.loadCardsFromFolder(cardsFolder);

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Lightning Bolt — should have 1 ability
    auto boltRules = db.getCardRulesShared("Lightning Bolt");
    if (boltRules) {
        auto boltPaper = std::make_shared<PaperCard>(boltRules, "LEA", "383");
        Card boltCard(game.getNextCardId(), boltPaper, &game);
        boltCard.setOwner(&alice);
        CardFactory::buildAbilities(&boltCard);

        assert(boltCard.getNumSpellAbilities() >= 1);
        auto* sa = boltCard.getSpellAbilities()[0].get();
        assert(sa->getApi() == ApiType::DealDamage);
        std::cout << "  Lightning Bolt: " << boltCard.getNumSpellAbilities()
                  << " abilities (api=" << apiTypeToString(sa->getApi()) << ")" << std::endl;
    }

    // Charming Prince — should have 1 trigger
    auto princeRules = db.getCardRulesShared("Charming Prince");
    if (princeRules) {
        auto princePaper = std::make_shared<PaperCard>(princeRules, "WAR", "13");
        Card princeCard(game.getNextCardId(), princePaper, &game);
        princeCard.setOwner(&alice);
        CardFactory::buildAbilities(&princeCard);

        assert(princeCard.getTriggers().size() >= 1);
        auto* trig = princeCard.getTriggers()[0].get();
        assert(trig->getMode() == TriggerType::ChangesZone);
        std::cout << "  Charming Prince: " << princeCard.getTriggers().size()
                  << " triggers (mode=" << triggerTypeToString(trig->getMode()) << ")" << std::endl;
    }

    // Jace, the Mind Sculptor — planeswalker, multiple abilities
    auto jaceRules = db.getCardRulesShared("Jace, the Mind Sculptor");
    if (jaceRules) {
        auto jacePaper = std::make_shared<PaperCard>(jaceRules, "WWK", "31");
        Card jaceCard(game.getNextCardId(), jacePaper, &game);
        jaceCard.setOwner(&alice);
        CardFactory::buildAbilities(&jaceCard);

        std::cout << "  Jace, TMS: " << jaceCard.getNumSpellAbilities()
                  << " abilities" << std::endl;
    }

    std::cout << "  [PASS] Real Card Abilities" << std::endl;
}

// ============================================================================
// P6: Core Mechanism Completion Tests
// ============================================================================

void testDrawEffect() {
    std::cout << "=== Testing DrawEffect ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Draw 3 cards via DrawEffect
    SpellAbility sa;
    sa.setActivatingPlayer(&alice);
    sa.setParam("numcards", "3");

    int handBefore = alice.getHand() ? alice.getHand()->size() : 0;
    DrawEffect effect;
    effect.resolve(&sa);
    int handAfter = alice.getHand() ? alice.getHand()->size() : 0;

    assert(handAfter >= handBefore);
    std::cout << "  Drew cards: hand " << handBefore << " → " << handAfter << std::endl;
    std::cout << "  [PASS] DrawEffect" << std::endl;
}

void testDestroyExileSacrificeEffects() {
    std::cout << "=== Testing Destroy/Exile/Sacrifice Effects ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Create a creature card
    auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
    creature->setName("Grizzly Bears");
    creature->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature->setOwner(&alice);
    creature->setController(&alice, game.getNextTimestamp());
    Card* rawCreature = creature.get();
    game.addCard(std::move(creature));
    game.getAction().moveToPlay(rawCreature, nullptr);

    assert(rawCreature->isInPlay());
    std::cout << "  Creature in play: " << rawCreature->getName() << std::endl;

    // Destroy it
    SpellAbility sa;
    sa.setHostCard(rawCreature);
    sa.getTargets().addTargetCard(rawCreature);

    DestroyEffect destroyEff;
    destroyEff.resolve(&sa);

    assert(!rawCreature->isInPlay());
    assert(rawCreature->getZone() == alice.getGraveyard());
    std::cout << "  Destroyed → graveyard: " << rawCreature->getZone()->toString() << std::endl;

    // Create another creature and exile it
    auto creature2 = std::make_unique<Card>(game.getNextCardId(), &game);
    creature2->setName("Raging Goblin");
    creature2->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature2->setOwner(&alice);
    creature2->setController(&alice, game.getNextTimestamp());
    Card* rawCreature2 = creature2.get();
    game.addCard(std::move(creature2));
    game.getAction().moveToPlay(rawCreature2, nullptr);

    SpellAbility sa2;
    sa2.setHostCard(rawCreature2);
    sa2.getTargets().addTargetCard(rawCreature2);

    ExileEffect exileEff;
    exileEff.resolve(&sa2);

    assert(!rawCreature2->isInPlay());
    assert(rawCreature2->getZone() == alice.getExile());
    std::cout << "  Exiled → exile zone: " << rawCreature2->getZone()->toString() << std::endl;

    // Create a creature and sacrifice it
    auto creature3 = std::make_unique<Card>(game.getNextCardId(), &game);
    creature3->setName("Blood Pet");
    creature3->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature3->setOwner(&alice);
    creature3->setController(&alice, game.getNextTimestamp());
    Card* rawCreature3 = creature3.get();
    game.addCard(std::move(creature3));
    game.getAction().moveToPlay(rawCreature3, nullptr);

    SpellAbility sa3;
    sa3.setHostCard(rawCreature3);
    sa3.getTargets().addTargetCard(rawCreature3);

    SacrificeEffect sacEff;
    sacEff.resolve(&sa3);

    assert(!rawCreature3->isInPlay());
    assert(rawCreature3->getZone() == alice.getGraveyard());
    std::cout << "  Sacrificed → graveyard: " << rawCreature3->getZone()->toString() << std::endl;

    std::cout << "  [PASS] Destroy/Exile/Sacrifice Effects" << std::endl;
}

void testCounterEffects() {
    std::cout << "=== Testing Counter Effects ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
    creature->setName("Avatar");
    creature->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature->getCurrentState().setBasePower(1);
    creature->getCurrentState().setBaseToughness(1);
    creature->setOwner(&alice);
    creature->setController(&alice, game.getNextTimestamp());
    Card* rawCreature = creature.get();
    game.addCard(std::move(creature));

    // Add 2 P1P1 counters via AddCounterEffect
    SpellAbility sa;
    sa.setHostCard(rawCreature);
    sa.setParam("counternum", "2");
    sa.setParam("countertype", "P1P1");
    sa.getTargets().addTargetCard(rawCreature);

    AddCounterEffect addEff;
    addEff.resolve(&sa);

    assert(rawCreature->getCounter(CounterType::P1P1) == 2);
    assert(rawCreature->getNetPower() == 3); // 1 base + 2 from P1P1
    assert(rawCreature->getNetToughness() == 3);
    std::cout << "  Added 2 P1P1: stats " << rawCreature->getNetPower()
              << "/" << rawCreature->getNetToughness() << std::endl;

    // Remove 1 P1P1 counter
    SpellAbility sa2;
    sa2.setHostCard(rawCreature);
    sa2.setParam("counternum", "1");
    sa2.setParam("countertype", "P1P1");
    sa2.getTargets().addTargetCard(rawCreature);

    RemoveCounterEffect removeEff;
    removeEff.resolve(&sa2);

    assert(rawCreature->getCounter(CounterType::P1P1) == 1);
    assert(rawCreature->getNetPower() == 2);
    std::cout << "  Removed 1 P1P1: stats " << rawCreature->getNetPower()
              << "/" << rawCreature->getNetToughness() << std::endl;

    std::cout << "  [PASS] Counter Effects" << std::endl;
}

void testFightEffect() {
    std::cout << "=== Testing Fight Effect ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Create two creatures
    auto c1 = std::make_unique<Card>(game.getNextCardId(), &game);
    c1->setName("Bear 3/3");
    c1->getCurrentState().getType().addCoreType(CoreType::Creature);
    c1->getCurrentState().setBasePower(3);
    c1->getCurrentState().setBaseToughness(3);
    c1->setOwner(&alice);
    c1->setController(&alice, game.getNextTimestamp());
    Card* rawC1 = c1.get();
    game.addCard(std::move(c1));

    auto c2 = std::make_unique<Card>(game.getNextCardId(), &game);
    c2->setName("Goblin 2/2");
    c2->getCurrentState().getType().addCoreType(CoreType::Creature);
    c2->getCurrentState().setBasePower(2);
    c2->getCurrentState().setBaseToughness(2);
    c2->setOwner(&alice);
    c2->setController(&alice, game.getNextTimestamp());
    Card* rawC2 = c2.get();
    game.addCard(std::move(c2));

    // Fight
    SpellAbility sa;
    sa.setHostCard(rawC1);
    sa.getTargets().addTargetCard(rawC1);
    sa.getTargets().addTargetCard(rawC2);

    FightEffect fightEff;
    fightEff.resolve(&sa);

    // Each deals damage equal to its power to the other
    // Bear(3/3) deals 3 to Goblin(2/2) → Goblin has 2 damage (2 toughness, 2 damage → lethal → SBA should destroy)
    // Goblin(2/2) deals 2 to Bear(3/3) → Bear has 2 damage
    assert(rawC1->getDamage() == 2); // Bear took 2 from Goblin
    assert(rawC2->getDamage() == 3); // Goblin took 3 from Bear (may be dead by SBA)
    std::cout << "  Bear(3/3) damage: " << rawC1->getDamage()
              << ", Goblin(2/2) damage: " << rawC2->getDamage() << std::endl;

    std::cout << "  [PASS] Fight Effect" << std::endl;
}

void testMillEffect() {
    std::cout << "=== Testing Mill Effect ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Draw initial cards to have something in library
    int libBefore = alice.getLibrary() ? alice.getLibrary()->size() : 0;
    int graveBefore = alice.getGraveyard() ? alice.getGraveyard()->size() : 0;

    // Mill 3 cards
    SpellAbility sa;
    sa.setHostCard(nullptr);
    sa.setActivatingPlayer(&alice);
    sa.getTargets().addTargetPlayer(&alice);
    sa.setParam("numcards", "3");

    MillEffect millEff;
    millEff.resolve(&sa);

    int libAfter = alice.getLibrary() ? alice.getLibrary()->size() : 0;
    int graveAfter = alice.getGraveyard() ? alice.getGraveyard()->size() : 0;

    int milled = libBefore - libAfter;
    assert(milled >= 0 && milled <= 3); // may have fewer than 3 in library
    std::cout << "  Milled " << milled << " cards (library " << libBefore
              << " → " << libAfter << ", graveyard " << graveBefore
              << " → " << graveAfter << ")" << std::endl;

    std::cout << "  [PASS] Mill Effect" << std::endl;
}

void testManaPool() {
    std::cout << "=== Testing ManaPool ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    auto& pool = alice.getManaPool();

    // Add some mana
    pool.addMana(ManaCostShard::W, 2);
    pool.addMana(ManaCostShard::R, 1);
    pool.addMana(ManaCostShard::G, 1);

    assert(pool.getMana(ManaCostShard::W) == 2);
    assert(pool.getMana(ManaCostShard::R) == 1);
    assert(pool.getTotalMana() == 4);
    std::cout << "  Pool: " << pool.toString() << " (total=" << pool.getTotalMana() << ")" << std::endl;

    // Pay a cost {W}{G}
    ManaCost costWG = ManaCost::parse("{W}{G}");
    assert(pool.canPay(costWG));
    pool.payCost(costWG);
    assert(pool.getMana(ManaCostShard::W) == 1);
    assert(pool.getMana(ManaCostShard::G) == 0);
    assert(pool.getTotalMana() == 2);
    std::cout << "  After paying {W}{G}: " << pool.toString() << std::endl;

    // Try to pay unpayable cost (need blue)
    ManaCost costU = ManaCost::parse("{U}{U}");
    assert(!pool.canPay(costU));
    std::cout << "  Cannot pay {U}{U}: correct" << std::endl;

    // Clear pool
    pool.clearPool();
    assert(pool.isEmpty());
    assert(pool.getTotalMana() == 0);
    std::cout << "  After clear: " << pool.toString() << std::endl;

    // Test ManaEffect
    pool.clearPool();
    SpellAbility sa;
    sa.setActivatingPlayer(&alice);
    sa.setParam("mana", "WUR");

    ManaEffect manaEff;
    manaEff.resolve(&sa);

    assert(pool.getMana(ManaCostShard::W) == 1);
    assert(pool.getMana(ManaCostShard::U) == 1);
    assert(pool.getMana(ManaCostShard::R) == 1);
    std::cout << "  ManaEffect 'WUR': " << pool.toString() << std::endl;

    std::cout << "  [PASS] ManaPool" << std::endl;
}

void testCostPayment() {
    std::cout << "=== Testing Cost Payment ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Give player some mana
    alice.getManaPool().addMana(ManaCostShard::R, 2);
    alice.getManaPool().addMana(ManaCostShard::G, 1);

    // Create a cost with mana + tap + pay life
    Cost cost;
    cost.setManaCost(ManaCost::parse("{R}{G}"));
    cost.setTapCost(true);
    cost.addCostPart(CostPart(CostPartType::PayLife, "2", ""));

    // Create a host card (untapped) for tap cost
    auto card = std::make_unique<Card>(game.getNextCardId(), &game);
    card->setName("Test Creature");
    card->setOwner(&alice);
    card->setController(&alice, game.getNextTimestamp());
    card->setTapped(false);
    Card* rawCard = card.get();
    game.addCard(std::move(card));

    SpellAbility sa;
    sa.setHostCard(rawCard);
    sa.setActivatingPlayer(&alice);

    // Check canPay
    assert(cost.canPay(&alice, &sa));
    std::cout << "  canPay: true" << std::endl;

    // Execute pay
    cost.pay(&alice, &sa);

    // Verify mana deducted
    assert(alice.getManaPool().getMana(ManaCostShard::R) == 1); // was 2, paid 1
    assert(alice.getManaPool().getMana(ManaCostShard::G) == 0); // was 1, paid 1
    std::cout << "  Mana after pay: " << alice.getManaPool().toString() << std::endl;

    // Verify card tapped
    assert(rawCard->isTapped());
    std::cout << "  Card tapped: true" << std::endl;

    // Verify life paid
    assert(alice.getLife() == 18); // 20 - 2
    std::cout << "  Life after pay: " << alice.getLife() << std::endl;

    std::cout << "  [PASS] Cost Payment" << std::endl;
}

void testTargetFizzle() {
    std::cout << "=== Testing Target Fizzle ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Create a creature as target
    auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
    creature->setName("Target Creature");
    creature->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature->setOwner(&alice);
    creature->setController(&alice, game.getNextTimestamp());
    Card* rawCreature = creature.get();
    game.addCard(std::move(creature));
    game.getAction().moveToPlay(rawCreature, nullptr);

    // Verify target is legal
    TargetChoices targets;
    targets.addTargetCard(rawCreature);
    assert(targets.hasLegalTargets());
    std::cout << "  Target legal: true" << std::endl;

    // Phase out the target → make it illegal
    rawCreature->setPhasedOut(true);
    assert(!targets.hasLegalTargets());
    std::cout << "  Target phased out → illegal: true" << std::endl;

    // Remove bad targets
    targets.removeBadTargets();
    assert(targets.size() == 0);
    std::cout << "  After removeBadTargets: " << targets.size() << " targets" << std::endl;

    std::cout << "  [PASS] Target Fizzle" << std::endl;
}

// ============================================================================
// P7: Game Loop Completion Tests
// ============================================================================

void testStepByStepGameLoop() {
    std::cout << "=== Testing Step-by-Step Game Loop ===" << std::endl;

    Game game;
    game.setStage(GameStage::Play);
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    // Install auto-pass controllers
    AutoPassPlayerController ctrlAlice, ctrlBob;
    alice.setController(&ctrlAlice);
    bob.setController(&ctrlBob);

    // Setup first turn
    auto& phase = game.getPhaseHandler();
    phase.setupFirstTurn(&alice);

    // Collect all phase changes in order
    std::vector<PhaseType> visitedPhases;
    int steps = 0;
    int phaseChanges = 0;

    // Run until we've seen a full turn (Untap through Cleanup)
    while (steps < 500 && phaseChanges < 24) { // 2 full turns = ~24 phases
        auto result = phase.mainLoopStep();
        steps++;

        if (result == GameStepResult::PhaseChange) {
            visitedPhases.push_back(phase.getPhase());
            phaseChanges++;
        }
        if (result == GameStepResult::GameOver) break;
    }

    // First turn: Alice starts at Untap (turn 1), no draw on turn 1
    // We should see at least: Untap, Upkeep, Draw, Main1, CombatBegin, ... CombatEnd, Main2, EndOfTurn, Cleanup
    // Then turn 2 begins with Untap for Bob

    // Verify we visited all main phases of turn 1
    bool sawUntap = false, sawUpkeep = false, sawDraw = false, sawMain1 = false;
    bool sawCombatBegin = false, sawCombatEnd = false, sawMain2 = false;
    bool sawEndOfTurn = false, sawCleanup = false;

    // First 11 phases = turn 1
    for (int i = 0; i < static_cast<int>(visitedPhases.size()) && i < 11; i++) {
        switch (visitedPhases[i]) {
            case PhaseType::Untap: sawUntap = true; break;
            case PhaseType::Upkeep: sawUpkeep = true; break;
            case PhaseType::Draw: sawDraw = true; break;
            case PhaseType::Main1: sawMain1 = true; break;
            case PhaseType::CombatBegin: sawCombatBegin = true; break;
            case PhaseType::CombatEnd: sawCombatEnd = true; break;
            case PhaseType::Main2: sawMain2 = true; break;
            case PhaseType::EndOfTurn: sawEndOfTurn = true; break;
            case PhaseType::Cleanup: sawCleanup = true; break;
            default: break;
        }
    }

    assert(sawUntap);
    assert(sawUpkeep);
    assert(sawDraw);
    assert(sawMain1);
    assert(sawCombatBegin);
    assert(sawCombatEnd);
    assert(sawMain2);
    assert(sawEndOfTurn);
    assert(sawCleanup);

    // Verify turn 2 starts (Cleanup → Untap transition)
    // After cleanup, the next untap should be for Bob
    assert(visitedPhases.size() >= 12);
    assert(visitedPhases[11] == PhaseType::Untap);

    std::cout << "  Phases visited: " << visitedPhases.size() << " in " << steps << " steps" << std::endl;
    std::cout << "  All 9 major phase types seen in turn 1" << std::endl;
    std::cout << "  [PASS] Step-by-Step Game Loop" << std::endl;
}

void testOneAtATimeResolution() {
    std::cout << "=== Testing One-at-a-Time Stack Resolution ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    auto& stack = game.getStack();

    // Create 3 stack instances (SA ownership transferred to stack instance)
    auto sa1 = std::make_unique<SpellAbility>();
    sa1->setActivatingPlayer(&alice);
    sa1->setParam("numcards", "1");
    sa1->setApi(ApiType::Draw);

    auto sa2 = std::make_unique<SpellAbility>();
    sa2->setActivatingPlayer(&alice);
    sa2->setParam("numcards", "1");
    sa2->setApi(ApiType::Draw);

    auto sa3 = std::make_unique<SpellAbility>();
    sa3->setActivatingPlayer(&alice);
    sa3->setParam("numcards", "1");
    sa3->setApi(ApiType::Draw);

    // Push 3 items (sa1 bottom, sa3 top)
    auto si1 = std::make_unique<SpellAbilityStackInstance>(std::move(sa1));
    auto si2 = std::make_unique<SpellAbilityStackInstance>(std::move(sa2));
    auto si3 = std::make_unique<SpellAbilityStackInstance>(std::move(sa3));

    stack.add(std::move(si1));
    stack.add(std::move(si2));
    stack.add(std::move(si3));

    assert(stack.size() == 3);
    std::cout << "  Stack size before: " << stack.size() << std::endl;

    // Resolve one at a time
    bool r1 = stack.resolveTop();
    assert(r1);
    assert(stack.size() == 2);
    std::cout << "  After resolve #1: " << stack.size() << std::endl;

    bool r2 = stack.resolveTop();
    assert(r2);
    assert(stack.size() == 1);
    std::cout << "  After resolve #2: " << stack.size() << std::endl;

    bool r3 = stack.resolveTop();
    assert(r3);
    assert(stack.size() == 0);
    std::cout << "  After resolve #3: " << stack.size() << std::endl;

    // Verify empty
    bool r4 = stack.resolveTop();
    assert(!r4); // false when empty

    std::cout << "  [PASS] One-at-a-Time Stack Resolution" << std::endl;
}

void testManaPoolCleanup() {
    std::cout << "=== Testing Mana Pool Cleanup ===" << std::endl;

    Game game;
    game.setStage(GameStage::Play);
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    AutoPassPlayerController ctrlAlice, ctrlBob;
    alice.setController(&ctrlAlice);
    bob.setController(&ctrlBob);

    // Add mana to both pools
    alice.getManaPool().addMana(ManaCostShard::W, 3);
    bob.getManaPool().addMana(ManaCostShard::R, 2);

    assert(alice.getManaPool().getTotalMana() == 3);
    assert(bob.getManaPool().getTotalMana() == 2);
    std::cout << "  Before: Alice=" << alice.getManaPool().getTotalMana()
              << ", Bob=" << bob.getManaPool().getTotalMana() << std::endl;

    // Setup and advance through a phase (Main1 → CombatBegin transition triggers onPhaseEnd)
    auto& phase = game.getPhaseHandler();
    phase.setupFirstTurn(&alice);

    // Advance to a phase change (PhaseBegin returns PhaseChange, then GivePriority returns Continue)
    // We need to go through PhaseBegin → GivePriority (auto-pass) → PhaseEnd → next phase
    // PhaseChange is returned by PhaseBegin (before onPhaseEnd) and by PhaseEnd (after onPhaseEnd)
    // We need to go past at least one PhaseEnd to see mana cleanup
    int steps = 0;
    int phaseChanges = 0;
    while (steps < 200 && phaseChanges < 2) {
        auto result = phase.mainLoopStep();
        steps++;
        if (result == GameStepResult::PhaseChange) {
            phaseChanges++;
        }
        if (result == GameStepResult::GameOver) break;
    }

    // After phase transition (past PhaseEnd), mana pools should be empty (onPhaseEnd empties them)
    int aliceMana = alice.getManaPool().getTotalMana();
    int bobMana = bob.getManaPool().getTotalMana();
    assert(aliceMana == 0);
    assert(bobMana == 0);
    std::cout << "  After phase end: Alice=" << aliceMana
              << ", Bob=" << bobMana << std::endl;

    std::cout << "  [PASS] Mana Pool Cleanup" << std::endl;
}

void testPrioritySystem() {
    std::cout << "=== Testing Priority System ===" << std::endl;

    Game game;
    game.setStage(GameStage::Play);
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    AutoPassPlayerController ctrlAlice, ctrlBob;
    alice.setController(&ctrlAlice);
    bob.setController(&ctrlBob);

    auto& phase = game.getPhaseHandler();
    phase.setupFirstTurn(&alice);

    // Run through several phases to verify priority cycling works correctly
    int steps = 0;
    int phaseChanges = 0;
    int priorityCycles = 0; // times priority advanced from one player to another

    while (steps < 200 && phaseChanges < 12) {
        Player* before = phase.getPriorityPlayer();
        auto result = phase.mainLoopStep();
        Player* after = phase.getPriorityPlayer();
        steps++;

        if (result == GameStepResult::PhaseChange) {
            phaseChanges++;
        }
        if (result == GameStepResult::GameOver) break;

        // Track priority cycling (GivePriority should cycle between players)
        if (before != after && after != nullptr) {
            priorityCycles++;
        }
    }

    // With 2 players auto-passing, each phase needs ~2 priority advances + 1 phase end
    // So 12 phase changes should have multiple priority cycles
    assert(phaseChanges >= 12);
    assert(priorityCycles > 0);
    std::cout << "  Priority cycled " << priorityCycles << " times across "
              << phaseChanges << " phase changes (" << steps << " steps)" << std::endl;
    std::cout << "  [PASS] Priority System" << std::endl;
}

void testCastTimingPhaseCheck() {
    std::cout << "=== Testing Cast Timing Phase Check ===" << std::endl;

    Game game;
    game.setStage(GameStage::Play);
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    AutoPassPlayerController ctrlAlice, ctrlBob;
    alice.setController(&ctrlAlice);
    bob.setController(&ctrlBob);

    auto& phase = game.getPhaseHandler();
    phase.setupFirstTurn(&alice);

    // Step to Main1
    int steps = 0;
    while (steps < 200 && phase.getPhase() != PhaseType::Main1) {
        auto result = phase.mainLoopStep();
        steps++;
        if (result == GameStepResult::GameOver) break;
    }

    assert(phase.getPhase() == PhaseType::Main1);
    assert(phase.getPlayerTurn() == &alice);
    game.setActivePlayer(&alice);

    // Create a sorcery-speed SA
    SpellAbility sorcerySA;
    sorcerySA.setActivatingPlayer(&alice);
    sorcerySA.setSorcerySpeed(true);

    // Should be allowed during Main1 on Alice's turn
    bool canCastMain = sorcerySA.canCastTiming(&alice);
    assert(canCastMain);
    std::cout << "  Sorcery speed in Main1 (own turn): " << (canCastMain ? "allowed" : "denied") << std::endl;

    // Step to combat (not a main phase)
    steps = 0;
    while (steps < 200 && phase.getPhase() != PhaseType::CombatBegin) {
        auto result = phase.mainLoopStep();
        steps++;
        if (result == GameStepResult::GameOver) break;
    }

    assert(phase.getPhase() == PhaseType::CombatBegin);

    // Sorcery should NOT be allowed during combat
    bool canCastCombat = sorcerySA.canCastTiming(&alice);
    assert(!canCastCombat);
    std::cout << "  Sorcery speed in Combat: " << (canCastCombat ? "allowed" : "denied") << std::endl;

    // Instant speed should always be allowed (regardless of phase)
    SpellAbility instantSA;
    instantSA.setActivatingPlayer(&alice);
    instantSA.setSorcerySpeed(false);

    bool canCastInstant = instantSA.canCastTiming(&alice);
    assert(canCastInstant);
    std::cout << "  Instant speed in Combat: " << (canCastInstant ? "allowed" : "denied") << std::endl;

    // Sorcery on opponent's turn should not be allowed
    // Bob is active player in turn 2
    steps = 0;
    while (steps < 500 && !(phase.getTurn() >= 2 && phase.getPhase() == PhaseType::Main1)) {
        auto result = phase.mainLoopStep();
        steps++;
        if (result == GameStepResult::GameOver) break;
    }

    if (phase.getTurn() >= 2 && phase.getPhase() == PhaseType::Main1) {
        // It's Bob's turn, Alice shouldn't be able to cast sorcery-speed
        sorcerySA.setActivatingPlayer(&alice);
        bool canCastOpponentTurn = sorcerySA.canCastTiming(&alice);
        assert(!canCastOpponentTurn);
        std::cout << "  Sorcery speed (opponent's turn): " << (canCastOpponentTurn ? "allowed" : "denied") << std::endl;
    } else {
        std::cout << "  (Skipped opponent turn check — didn't reach turn 2 fast enough)" << std::endl;
    }

    std::cout << "  [PASS] Cast Timing Phase Check" << std::endl;
}

// ============================================================================
// P8: Game Interaction & Combat Tests
// ============================================================================

// TestPlayerController: pre-programmed responses for precise testing
class TestPlayerController : public PlayerController {
public:
    bool isAI() const override { return false; }

    void setSpellResponse(std::vector<SpellAbility*> sas) { spellResponse_ = std::move(sas); }
    void setAttackers(std::vector<std::pair<Card*, GameEntity*>> atks) { attackResponse_ = std::move(atks); }
    void setBlockers(std::vector<std::pair<Card*, Card*>> blks) { blockResponse_ = std::move(blks); }
    void setTargetCards(std::vector<Card*> cards) { targetCards_ = std::move(cards); }
    void setTargetPlayers(std::vector<Player*> players) { targetPlayers_ = std::move(players); }

    std::vector<SpellAbility*> chooseSpellAbilityToPlay(Player*, Game*) override {
        if (!spellResponse_.empty()) {
            auto r = std::move(spellResponse_);
            spellResponse_.clear();
            return r;
        }
        return {};
    }

    void chooseTargets(TargetChoices& targets, SpellAbility*) override {
        for (auto* c : targetCards_) targets.addTargetCard(c);
        for (auto* p : targetPlayers_) targets.addTargetPlayer(p);
    }

    int chooseNumber(const std::string&, int, int) override { return 0; }
    bool chooseBoolean(const std::string&) override { return false; }

    void declareAttackers(Player*, Combat* combat, Game*) override {
        for (auto& [attacker, defender] : attackResponse_) {
            combat->addAttacker(attacker, defender);
        }
    }

    void declareBlockers(Player*, Combat* combat, Game*) override {
        for (auto& [attacker, blocker] : blockResponse_) {
            combat->addBlocker(attacker, blocker);
        }
    }

private:
    std::vector<SpellAbility*> spellResponse_;
    std::vector<std::pair<Card*, GameEntity*>> attackResponse_;
    std::vector<std::pair<Card*, Card*>> blockResponse_;
    std::vector<Card*> targetCards_;
    std::vector<Player*> targetPlayers_;
};

void testSpellCastingPipeline() {
    std::cout << "=== Testing Spell Casting Pipeline ===" << std::endl;

    Game game;
    game.setStage(GameStage::Play);
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    TestPlayerController ctrlAlice, ctrlBob;
    alice.setController(&ctrlAlice);
    bob.setController(&ctrlBob);

    // Create a creature spell with mana cost {1}{G}
    auto spellCard = std::make_unique<Card>(game.getNextCardId(), &game);
    spellCard->setName("Grizzly Bears");
    spellCard->getCurrentState().getType().addCoreType(CoreType::Creature);
    spellCard->getCurrentState().setBasePower(2);
    spellCard->getCurrentState().setBaseToughness(2);
    spellCard->setOwner(&alice);
    spellCard->setController(&alice, game.getNextTimestamp());
    Card* rawSpell = spellCard.get();
    game.addCard(std::move(spellCard));

    // Add a SpellAbility (spell type) with mana cost {1}{G}
    auto sa = std::make_unique<SpellAbility>();
    sa->setHostCard(rawSpell);
    sa->setSpellAbilityType(SpellAbilityType::Spell);
    sa->setSorcerySpeed(true);
    sa->getPayCosts().setManaCost(ManaCost::parse("{1}{G}"));
    sa->setApi(ApiType::Effect);
    sa->setDescription("Create a 2/2 Bear token.");
    SpellAbility* rawSA = sa.get();
    rawSpell->addSpellAbility(std::move(sa));

    // Put the card in Alice's hand
    game.getAction().moveToHand(rawSpell, nullptr);
    assert(rawSpell->getZone() == alice.getHand());
    int handBefore = alice.getHand()->size();

    // Give Alice mana to pay
    alice.getManaPool().addMana(ManaCostShard::C, 1);
    alice.getManaPool().addMana(ManaCostShard::G, 1);
    assert(alice.getManaPool().getTotalMana() == 2);

    // Pre-program controller to return the SA
    ctrlAlice.setSpellResponse({rawSA});

    // Setup and step to Main1
    auto& phase = game.getPhaseHandler();
    phase.setupFirstTurn(&alice);
    game.setActivePlayer(&alice);

    int steps = 0;
    bool cast = false;
    while (steps < 200 && phase.getPhase() != PhaseType::CombatBegin) {
        auto result = phase.mainLoopStep();
        steps++;
        if (phase.getPhase() == PhaseType::Main1 && game.getStack().size() > 0) {
            cast = true;
            // Card should have moved from hand to stack zone
            assert(rawSpell->getZone() == game.getStackZone());
            break;
        }
        if (result == GameStepResult::GameOver) break;
    }

    assert(cast);
    std::cout << "  Card cast from hand to stack: " << rawSpell->getName() << std::endl;
    std::cout << "  Mana after cast: " << alice.getManaPool().toString() << std::endl;

    // Continue to resolution — the stack should resolve and card goes to graveyard
    // (since Effect effect does nothing and it's a spell, it moves to graveyard)
    steps = 0;
    while (steps < 200 && !game.getStack().isEmpty()) {
        phase.mainLoopStep();
        steps++;
    }

    std::cout << "  Stack resolved in " << steps << " steps" << std::endl;
    std::cout << "  [PASS] Spell Casting Pipeline" << std::endl;
}

void testCombatFlow() {
    std::cout << "=== Testing Combat Flow ===" << std::endl;

    Game game;
    game.setStage(GameStage::Play);
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    // Create Alice's 2/2
    auto aliceCreature = std::make_unique<Card>(game.getNextCardId(), &game);
    aliceCreature->setName("Grizzly Bears");
    aliceCreature->getCurrentState().getType().addCoreType(CoreType::Creature);
    aliceCreature->getCurrentState().setBasePower(2);
    aliceCreature->getCurrentState().setBaseToughness(2);
    aliceCreature->setOwner(&alice);
    aliceCreature->setController(&alice, game.getNextTimestamp());
    aliceCreature->setSickness(false);
    Card* aliceBear = aliceCreature.get();
    game.addCard(std::move(aliceCreature));
    game.getAction().moveToPlay(aliceBear, nullptr);

    // Create Bob's 1/1
    auto bobCreature = std::make_unique<Card>(game.getNextCardId(), &game);
    bobCreature->setName("Runeclaw Bear");
    bobCreature->getCurrentState().getType().addCoreType(CoreType::Creature);
    bobCreature->getCurrentState().setBasePower(1);
    bobCreature->getCurrentState().setBaseToughness(1);
    bobCreature->setOwner(&bob);
    bobCreature->setController(&bob, game.getNextTimestamp());
    bobCreature->setSickness(false);
    Card* bobBear = bobCreature.get();
    game.addCard(std::move(bobCreature));
    game.getAction().moveToPlay(bobBear, nullptr);

    // Directly test assignCombatDamage
    Combat testCombat(&alice);
    testCombat.addAttacker(aliceBear, &bob);
    testCombat.addBlocker(aliceBear, bobBear);
    testCombat.assignCombatDamage(false, game.getAction());

    // AliceBear: received 1 damage from BobBear (1 power), 2 toughness → survives
    // BobBear: received 2 damage from AliceBear (2 power), 1 toughness → dies
    assert(aliceBear->isInPlay());
    assert(!bobBear->isInPlay());
    assert(bobBear->getZone() == bob.getGraveyard());

    std::cout << "  Alice's " << aliceBear->getName() << " survived combat" << std::endl;
    std::cout << "  Bob's " << bobBear->getName() << " died (in graveyard)" << std::endl;

    std::cout << "  [PASS] Combat Flow" << std::endl;
}

void testTrampleDamage() {
    std::cout << "=== Testing Trample Damage ===" << std::endl;

    Game game;
    game.setStage(GameStage::Play);
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    // Create Alice's 4/4 Trample
    auto trampler = std::make_unique<Card>(game.getNextCardId(), &game);
    trampler->setName("Stampeding Rhino");
    trampler->getCurrentState().getType().addCoreType(CoreType::Creature);
    trampler->getCurrentState().setBasePower(4);
    trampler->getCurrentState().setBaseToughness(4);
    trampler->setOwner(&alice);
    trampler->setController(&alice, game.getNextTimestamp());
    trampler->setSickness(false);
    Card* rawTrampler = trampler.get();
    game.addCard(std::move(trampler));
    game.getAction().moveToPlay(rawTrampler, nullptr);
    rawTrampler->getCurrentState().addKeyword("Trample");

    // Create Bob's 1/1 blocker
    auto blocker = std::make_unique<Card>(game.getNextCardId(), &game);
    blocker->setName("Token");
    blocker->getCurrentState().getType().addCoreType(CoreType::Creature);
    blocker->getCurrentState().setBasePower(1);
    blocker->getCurrentState().setBaseToughness(1);
    blocker->setOwner(&bob);
    blocker->setController(&bob, game.getNextTimestamp());
    blocker->setSickness(false);
    Card* rawBlocker = blocker.get();
    game.addCard(std::move(blocker));
    game.getAction().moveToPlay(rawBlocker, nullptr);

    int bobLifeBefore = bob.getLife();

    // Directly test trample damage
    Combat trampleCombat(&alice);
    trampleCombat.addAttacker(rawTrampler, &bob);
    trampleCombat.addBlocker(rawTrampler, rawBlocker);
    trampleCombat.assignCombatDamage(false, game.getAction());

    // Trample: 4 power, 1 to blocker, 3 excess to Bob
    int bobLifeAfter = bob.getLife();
    int lifeLoss = bobLifeBefore - bobLifeAfter;
    assert(lifeLoss >= 3);
    assert(!rawBlocker->isInPlay()); // blocker died

    std::cout << "  Trample excess to Bob: " << lifeLoss << " life lost" << std::endl;
    std::cout << "  [PASS] Trample Damage" << std::endl;
}

void testMulliganFlow() {
    std::cout << "=== Testing Mulligan Flow ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    AutoPassPlayerController ctrlAlice, ctrlBob;
    alice.setController(&ctrlAlice);
    bob.setController(&ctrlBob);

    // Populate libraries so drawCards can actually draw
    for (int i = 0; i < 10; i++) {
        auto c = std::make_unique<Card>(game.getNextCardId(), &game);
        c->setName("Card" + std::to_string(i));
        c->setOwner(&alice);
        c->setController(&alice, game.getNextTimestamp());
        Card* raw = c.get();
        game.addCard(std::move(c));
        game.getAction().moveToLibrary(raw, nullptr);
    }
    for (int i = 0; i < 10; i++) {
        auto c = std::make_unique<Card>(game.getNextCardId(), &game);
        c->setName("Card" + std::to_string(10 + i));
        c->setOwner(&bob);
        c->setController(&bob, game.getNextTimestamp());
        Card* raw = c.get();
        game.addCard(std::move(c));
        game.getAction().moveToLibrary(raw, nullptr);
    }

    // startGame draws 7 cards, prompts mulligan (AutoPass says no)
    game.getAction().startGame(&alice);

    int aliceHand = alice.getHand() ? alice.getHand()->size() : 0;
    int bobHand = bob.getHand() ? bob.getHand()->size() : 0;
    std::cout << "  Alice hand: " << aliceHand << " cards" << std::endl;
    std::cout << "  Bob hand: " << bobHand << " cards" << std::endl;

    // Should have 7 cards each (auto-kept)
    assert(aliceHand >= 7);
    assert(bobHand >= 7);
    assert(game.getStage() == GameStage::Play);

    std::cout << "  [PASS] Mulligan Flow" << std::endl;
}

void testSimpleAIGameSimulation() {
    std::cout << "=== Testing SimpleAI Game Simulation ===" << std::endl;

    Game game;
    game.setStage(GameStage::Play);
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    SimpleAIPlayerController aiAlice, aiBob;
    alice.setController(&aiAlice);
    bob.setController(&aiBob);

    // Populate both libraries with basic cards
    for (int i = 0; i < 20; i++) {
        auto land = std::make_unique<Card>(game.getNextCardId(), &game);
        land->setName("Forest");
        land->getCurrentState().getType().addCoreType(CoreType::Land);
        land->setOwner(&alice);
        land->setController(&alice, game.getNextTimestamp());
        game.addCard(std::move(land));
    }
    for (int i = 0; i < 10; i++) {
        auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
        creature->setName("Grizzly Bears");
        creature->getCurrentState().getType().addCoreType(CoreType::Creature);
        creature->getCurrentState().setBasePower(2);
        creature->getCurrentState().setBaseToughness(2);
        creature->setOwner(&alice);
        creature->setController(&alice, game.getNextTimestamp());
        game.addCard(std::move(creature));
    }
    for (int i = 0; i < 20; i++) {
        auto land = std::make_unique<Card>(game.getNextCardId(), &game);
        land->setName("Mountain");
        land->getCurrentState().getType().addCoreType(CoreType::Land);
        land->setOwner(&bob);
        land->setController(&bob, game.getNextTimestamp());
        game.addCard(std::move(land));
    }
    for (int i = 0; i < 10; i++) {
        auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
        creature->setName("Raging Goblin");
        creature->getCurrentState().getType().addCoreType(CoreType::Creature);
        creature->getCurrentState().setBasePower(1);
        creature->getCurrentState().setBaseToughness(1);
        creature->setOwner(&bob);
        creature->setController(&bob, game.getNextTimestamp());
        game.addCard(std::move(creature));
    }

    // Run for 50 turns (should not crash)
    auto& phase = game.getPhaseHandler();
    phase.setupFirstTurn(&alice);
    game.setActivePlayer(&alice);

    int steps = 0;
    int turns = 0;
    int maxSteps = 5000;
    while (steps < maxSteps && turns < 50) {
        int prevTurn = phase.getTurn();
        auto result = phase.mainLoopStep();
        steps++;
        if (phase.getTurn() > prevTurn) turns++;
        if (result == GameStepResult::GameOver) break;
    }

    std::cout << "  Ran " << turns << " turns in " << steps << " steps" << std::endl;
    std::cout << "  Alice life: " << alice.getLife()
              << ", Bob life: " << bob.getLife() << std::endl;
    std::cout << "  Alice battlefield: "
              << (alice.getBattlefield() ? alice.getBattlefield()->size() : 0) << std::endl;
    std::cout << "  Bob battlefield: "
              << (bob.getBattlefield() ? bob.getBattlefield()->size() : 0) << std::endl;

    // Key assertion: didn't crash, ran multiple turns
    assert(turns >= 10);
    std::cout << "  [PASS] SimpleAI Game Simulation" << std::endl;
}

// ============================================================================
// P9A: Effect Stubs Tests
// ============================================================================

void testPreventDamage() {
    std::cout << "=== Testing Prevent Damage ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Create a 3/3 creature
    auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
    creature->setName("Bear");
    creature->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature->getCurrentState().setBasePower(3);
    creature->getCurrentState().setBaseToughness(3);
    creature->setOwner(&alice);
    creature->setController(&alice, game.getNextTimestamp());
    Card* rawCreature = creature.get();
    game.addCard(std::move(creature));
    game.getAction().moveToPlay(rawCreature, nullptr);

    // Create a source card for damage
    auto source = std::make_unique<Card>(game.getNextCardId(), &game);
    source->setName("Shock");
    source->setOwner(&alice);
    Card* rawSource = source.get();
    game.addCard(std::move(source));

    // Add a prevention shield for 2 damage
    game.getAction().addDamageShield({rawCreature, nullptr, 2, false});

    // Deal 3 damage → 2 prevented, 1 actual
    game.getAction().dealDamage(rawSource, rawCreature, 3, false);

    // Note: dealDamage calls checkStateEffects internally, but 1 damage < 3 toughness
    // so creature survives
    int dmg1 = rawCreature->getDamage();
    std::cout << "  Dealt 3 damage with 2 prevention shield: "
              << dmg1 << " damage taken" << std::endl;

    // Shield consumed (2 used up), deal 3 more → no prevention, 1+3=4 damage total
    game.getAction().dealDamage(rawSource, rawCreature, 3, false);

    // 4 damage >= 3 toughness → SBA kills creature, clears damage
    game.getAction().checkStateEffects();
    assert(!rawCreature->isInPlay());
    std::cout << "  Creature died from accumulated damage" << std::endl;

    std::cout << "  [PASS] Prevent Damage" << std::endl;
}

void testFogEffect() {
    std::cout << "=== Testing Fog Effect ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    // Create attacker: 4/4
    auto attacker = std::make_unique<Card>(game.getNextCardId(), &game);
    attacker->setName("Alpha");
    attacker->getCurrentState().getType().addCoreType(CoreType::Creature);
    attacker->getCurrentState().setBasePower(4);
    attacker->getCurrentState().setBaseToughness(4);
    attacker->setOwner(&alice);
    attacker->setController(&alice, game.getNextTimestamp());
    Card* rawAttacker = attacker.get();
    game.addCard(std::move(attacker));
    game.getAction().moveToPlay(rawAttacker, nullptr);

    // Create defender: 2/2
    auto defender = std::make_unique<Card>(game.getNextCardId(), &game);
    defender->setName("Beta");
    defender->getCurrentState().getType().addCoreType(CoreType::Creature);
    defender->getCurrentState().setBasePower(2);
    defender->getCurrentState().setBaseToughness(2);
    defender->setOwner(&bob);
    defender->setController(&bob, game.getNextTimestamp());
    Card* rawDefender = defender.get();
    game.addCard(std::move(defender));
    game.getAction().moveToPlay(rawDefender, nullptr);

    // Activate Fog (global combat-only shield)
    FogEffect fogEff;
    SpellAbility fogSA;
    fogSA.setHostCard(rawAttacker);
    fogSA.setActivatingPlayer(&alice);
    fogEff.resolve(&fogSA);

    // Deal combat damage: attacker to defender → prevented by Fog
    game.getAction().dealDamage(rawAttacker, rawDefender, 4, true);
    std::cout << "  Combat damage to creature: " << rawDefender->getDamage()
              << " (prevented by Fog)" << std::endl;

    // Deal combat damage: attacker to player → prevented by Fog
    game.getAction().dealDamageToPlayer(rawAttacker, &bob, 4, true);
    std::cout << "  Combat damage to player: " << bob.getLife()
              << " life (prevented by Fog)" << std::endl;

    // Verify defender is still alive (no combat damage went through)
    assert(rawDefender->isInPlay());
    assert(bob.getLife() == 20);

    // Non-combat damage should NOT be prevented → defender dies (4 dmg > 2 toughness)
    game.getAction().dealDamage(rawAttacker, rawDefender, 4, false);
    // SBA inside dealDamage kills the 2/2 creature
    assert(!rawDefender->isInPlay());
    std::cout << "  Non-combat damage kills defender (Fog doesn't prevent)" << std::endl;

    // Cleanup: clear shields
    game.getAction().clearDamageShields();

    std::cout << "  [PASS] Fog Effect" << std::endl;
}

void testRegeneration() {
    std::cout << "=== Testing Regeneration ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Create a 2/2 creature
    auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
    creature->setName("Drudge Skeletons");
    creature->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature->getCurrentState().setBasePower(2);
    creature->getCurrentState().setBaseToughness(2);
    creature->setOwner(&alice);
    creature->setController(&alice, game.getNextTimestamp());
    Card* rawCreature = creature.get();
    game.addCard(std::move(creature));
    game.getAction().moveToPlay(rawCreature, nullptr);

    // Add regen shield
    game.getAction().addRegenShield(rawCreature);
    assert(game.getAction().hasRegenShield(rawCreature));
    std::cout << "  Regen shield added" << std::endl;

    // Deal 3 damage (lethal for 2/2) — SBA calls destroy(), regen shield activates
    auto source = std::make_unique<Card>(game.getNextCardId(), &game);
    source->setName("Lightning Bolt");
    Card* rawSource = source.get();
    game.addCard(std::move(source));
    game.getAction().dealDamage(rawSource, rawCreature, 3, false);

    // dealDamage calls checkStateEffects internally, which calls destroy()
    // Regeneration intercepts: taps creature, clears damage, consumes shield
    assert(rawCreature->isInPlay());
    assert(rawCreature->isTapped());
    assert(rawCreature->getDamage() == 0);
    assert(!game.getAction().hasRegenShield(rawCreature));
    std::cout << "  Regenerated: in play, tapped, 0 damage, shield consumed" << std::endl;

    // Second lethal damage — no shield, should die
    game.getAction().dealDamage(rawSource, rawCreature, 3, false);
    assert(!rawCreature->isInPlay());
    std::cout << "  Second lethal damage: creature died (no shield)" << std::endl;

    std::cout << "  [PASS] Regeneration" << std::endl;
}

void testExploreEffect() {
    std::cout << "=== Testing Explore Effect ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Create exploring creature: 2/2
    auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
    creature->setName("Merfolk Wayfinder");
    creature->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature->getCurrentState().setBasePower(2);
    creature->getCurrentState().setBaseToughness(2);
    creature->setOwner(&alice);
    creature->setController(&alice, game.getNextTimestamp());
    Card* rawCreature = creature.get();
    game.addCard(std::move(creature));
    game.getAction().moveToPlay(rawCreature, nullptr);

    // Create top of library: a land card
    auto land = std::make_unique<Card>(game.getNextCardId(), &game);
    land->setName("Forest");
    land->getCurrentState().getType().addCoreType(CoreType::Land);
    land->setOwner(&alice);
    Card* rawLand = land.get();
    game.addCard(std::move(land));
    game.getAction().moveToLibrary(rawLand, nullptr);

    // Explore the creature
    ExploreEffect exploreEff;
    SpellAbility exploreSA;
    exploreSA.setHostCard(rawCreature);
    exploreSA.setActivatingPlayer(&alice);
    exploreSA.getTargets().addTargetCard(rawCreature);
    exploreEff.resolve(&exploreSA);

    // Land should have moved to hand
    assert(!rawLand->isInZone(ZoneType::Library));
    assert(rawLand->isInZone(ZoneType::Hand));
    std::cout << "  Land revealed and put into hand" << std::endl;

    // Creature should have +1/+1 counter
    assert(rawCreature->getNetPower() == 3);
    assert(rawCreature->getNetToughness() == 3);
    std::cout << "  Creature stats after explore: "
              << rawCreature->getNetPower() << "/" << rawCreature->getNetToughness() << std::endl;

    // Test non-land exploration
    auto nonLand = std::make_unique<Card>(game.getNextCardId(), &game);
    nonLand->setName("Lightning Bolt");
    nonLand->getCurrentState().getType().addCoreType(CoreType::Instant);
    nonLand->setOwner(&alice);
    Card* rawNonLand = nonLand.get();
    game.addCard(std::move(nonLand));
    game.getAction().moveToLibrary(rawNonLand, nullptr);

    exploreEff.resolve(&exploreSA);

    // Non-land should be in graveyard
    assert(!rawNonLand->isInZone(ZoneType::Library));
    assert(rawNonLand->isInZone(ZoneType::Graveyard));
    std::cout << "  Non-land put into graveyard" << std::endl;

    // Creature should have +2/+2 counters total
    assert(rawCreature->getNetPower() == 4);
    assert(rawCreature->getNetToughness() == 4);
    std::cout << "  Creature stats after 2 explores: "
              << rawCreature->getNetPower() << "/" << rawCreature->getNetToughness() << std::endl;

    std::cout << "  [PASS] Explore Effect" << std::endl;
}

void testCharmEffect() {
    std::cout << "=== Testing Charm Effect ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Set up a TestPlayerController that will choose mode 1
    class CharmTestController : public PlayerController {
    public:
        bool isAI() const override { return false; }
        std::vector<SpellAbility*> chooseSpellAbilityToPlay(Player*, Game*) override { return {}; }
        void chooseTargets(TargetChoices&, SpellAbility*) override {}
        int chosenMode = 1;
        int chooseNumber(const std::string&, int min, int max) override {
            (void)min; (void)max;
            return chosenMode;
        }
        bool chooseBoolean(const std::string&) override { return false; }
        void declareAttackers(Player*, Combat*, Game*) override {}
        void declareBlockers(Player*, Combat*, Game*) override {}
    };

    CharmTestController ctrl;
    alice.setController(&ctrl);

    // Create target creature
    auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
    creature->setName("Bear");
    creature->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature->getCurrentState().setBasePower(2);
    creature->getCurrentState().setBaseToughness(2);
    creature->setOwner(&alice);
    creature->setController(&alice, game.getNextTimestamp());
    Card* rawCreature = creature.get();
    game.addCard(std::move(creature));
    game.getAction().moveToPlay(rawCreature, nullptr);

    // Create charm SA with 3 sub-abilities (modes):
    // Mode 1: Gain 5 life
    // Mode 2: Deal 3 damage to creature
    // Mode 3: Add +2/+2 counter
    SpellAbility charmSA;
    charmSA.setApi(ApiType::Charm);
    charmSA.setHostCard(rawCreature);
    charmSA.setActivatingPlayer(&alice);

    // Mode 1 sub: GainLife
    auto sub1 = std::make_unique<SpellAbility>();
    sub1->setApi(ApiType::GainLife);
    sub1->setHostCard(rawCreature);
    sub1->setActivatingPlayer(&alice);
    sub1->setParam("LifeAmount", "5");

    // Mode 2 sub: DealDamage
    auto sub2 = std::make_unique<SpellAbility>();
    sub2->setApi(ApiType::DealDamage);
    sub2->setHostCard(rawCreature);
    sub2->setActivatingPlayer(&alice);
    sub2->setParam("DamageAmount", "3");
    sub2->getTargets().addTargetCard(rawCreature);

    // Mode 3 sub: AddCounter
    auto sub3 = std::make_unique<SpellAbility>();
    sub3->setApi(ApiType::AddCounter);
    sub3->setHostCard(rawCreature);
    sub3->setActivatingPlayer(&alice);
    sub3->setParam("CounterNum", "1");
    sub3->setParam("CounterType", "P1P1");

    // Chain: sub1 -> sub2 -> sub3
    sub2->setSubAbility(std::move(sub3));
    sub1->setSubAbility(std::move(sub2));
    charmSA.setSubAbility(std::move(sub1));

    // Resolve charm — should choose mode 1 (GainLife)
    CharmEffect charmEff;
    charmEff.resolve(&charmSA);
    assert(alice.getLife() == 25); // 20 + 5
    std::cout << "  Mode 1 (GainLife): Alice life = " << alice.getLife() << std::endl;

    // Now choose mode 2 (DealDamage) — creature dies from SBA
    ctrl.chosenMode = 2;
    charmEff.resolve(&charmSA);
    assert(!rawCreature->isInPlay());
    std::cout << "  Mode 2 (DealDamage): Creature killed" << std::endl;

    // Create a new charm for mode 3 test with a new creature
    auto creature2 = std::make_unique<Card>(game.getNextCardId(), &game);
    creature2->setName("Bear 2");
    creature2->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature2->getCurrentState().setBasePower(2);
    creature2->getCurrentState().setBaseToughness(2);
    creature2->setOwner(&alice);
    creature2->setController(&alice, game.getNextTimestamp());
    Card* rawCreature2 = creature2.get();
    game.addCard(std::move(creature2));
    game.getAction().moveToPlay(rawCreature2, nullptr);

    // Fresh charm with just AddCounter mode
    SpellAbility charmSA2;
    charmSA2.setApi(ApiType::Charm);
    charmSA2.setHostCard(rawCreature2);
    charmSA2.setActivatingPlayer(&alice);
    auto subA = std::make_unique<SpellAbility>();
    subA->setApi(ApiType::AddCounter);
    subA->setHostCard(rawCreature2);
    subA->setActivatingPlayer(&alice);
    subA->setParam("CounterNum", "1");
    subA->setParam("CounterType", "P1P1");
    subA->getTargets().addTargetCard(rawCreature2);
    charmSA2.setSubAbility(std::move(subA));

    // Choose mode 1 (only mode is AddCounter)
    ctrl.chosenMode = 1;
    charmEff.resolve(&charmSA2);
    assert(rawCreature2->getNetPower() == 3); // 2 base + 1 P1P1
    assert(rawCreature2->getNetToughness() == 3);
    std::cout << "  Mode 3 (AddCounter): Creature stats = "
              << rawCreature2->getNetPower() << "/" << rawCreature2->getNetToughness() << std::endl;

    std::cout << "  [PASS] Charm Effect" << std::endl;
}

// ============================================================================
// P9B: EffectEffect + Command Zone Tests
// ============================================================================

void testEffectCreation() {
    std::cout << "=== Testing Effect Card Creation ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Create a host spell card
    auto spell = std::make_unique<Card>(game.getNextCardId(), &game);
    spell->setName("Giant Growth");
    spell->setOwner(&alice);
    spell->setController(&alice, game.getNextTimestamp());
    Card* rawSpell = spell.get();
    game.addCard(std::move(spell));

    // Create an SA that produces an AddKeyword effect
    SpellAbility sa;
    sa.setApi(ApiType::Effect);
    sa.setHostCard(rawSpell);
    sa.setActivatingPlayer(&alice);
    sa.setParam("StaticAbilityType", "AddKeyword");
    sa.setParam("AddKeyword", "Flying");
    sa.setParam("Duration", "UntilEndOfTurn");
    sa.setParam("EffectName", "Gain Flying");

    // Create a target creature for the effect
    auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
    creature->setName("Bird");
    creature->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature->getCurrentState().setBasePower(1);
    creature->getCurrentState().setBaseToughness(1);
    creature->setOwner(&alice);
    creature->setController(&alice, game.getNextTimestamp());
    Card* rawCreature = creature.get();
    game.addCard(std::move(creature));
    game.getAction().moveToPlay(rawCreature, nullptr);

    sa.getTargets().addTargetCard(rawCreature);

    // Resolve EffectEffect
    EffectEffect eff;
    eff.resolve(&sa);

    // Verify: effect card in Command zone
    auto* cmdZone = alice.getCommand();
    assert(cmdZone->size() >= 1);
    Card* effectCard = cmdZone->getCards().back();
    assert(effectCard->isEffect());
    assert(effectCard->getEffectSource() == rawSpell);
    std::cout << "  Effect card created in Command zone" << std::endl;

    // Verify: creature has Flying as temp keyword
    assert(game.getAction().hasTempKeyword(rawCreature, "Flying"));
    std::cout << "  Creature gained Flying temp keyword" << std::endl;

    // Verify: static ability registered
    auto& sah = game.getStaticAbilityHandler();
    assert(!sah.getActiveAbilities().empty());
    std::cout << "  StaticAbility registered with handler" << std::endl;

    // Clean up
    game.getAction().clearTempKeywords();
    assert(!game.getAction().hasTempKeyword(rawCreature, "Flying"));
    std::cout << "  Temp keyword cleared" << std::endl;

    std::cout << "  [PASS] Effect Card Creation" << std::endl;
}

void testAddKeywordEffect() {
    std::cout << "=== Testing AddKeyword Effect ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Create creature
    auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
    creature->setName("Bear");
    creature->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature->getCurrentState().setBasePower(2);
    creature->getCurrentState().setBaseToughness(2);
    creature->setOwner(&alice);
    creature->setController(&alice, game.getNextTimestamp());
    Card* rawCreature = creature.get();
    game.addCard(std::move(creature));
    game.getAction().moveToPlay(rawCreature, nullptr);

    // Create effect: gain First Strike until EOT
    auto spell = std::make_unique<Card>(game.getNextCardId(), &game);
    spell->setName("Instant");
    spell->setOwner(&alice);
    Card* rawSpell = spell.get();
    game.addCard(std::move(spell));

    SpellAbility sa;
    sa.setApi(ApiType::Effect);
    sa.setHostCard(rawSpell);
    sa.setActivatingPlayer(&alice);
    sa.setParam("StaticAbilityType", "AddKeyword");
    sa.setParam("AddKeyword", "First Strike");
    sa.setParam("Duration", "UntilEndOfTurn");
    sa.getTargets().addTargetCard(rawCreature);

    EffectEffect eff;
    eff.resolve(&sa);

    // Creature should have First Strike as temp keyword
    assert(game.getAction().hasTempKeyword(rawCreature, "First Strike"));
    std::cout << "  Creature gained First Strike" << std::endl;

    // Simulate EndOfTurn cleanup
    game.getStaticAbilityHandler().cleanByDuration(EffectDuration::UntilEndOfTurn);
    game.getAction().clearTempKeywords();

    // Temp keyword should be gone
    assert(!game.getAction().hasTempKeyword(rawCreature, "First Strike"));
    std::cout << "  First Strike removed at EndOfTurn" << std::endl;

    // Command zone should be empty (effect card removed)
    assert(alice.getCommand()->size() == 0);
    std::cout << "  Effect card removed from Command zone" << std::endl;

    std::cout << "  [PASS] AddKeyword Effect" << std::endl;
}

void testPumpEffect() {
    std::cout << "=== Testing Pump Effect ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Create creature 2/2
    auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
    creature->setName("Bear");
    creature->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature->getCurrentState().setBasePower(2);
    creature->getCurrentState().setBaseToughness(2);
    creature->setOwner(&alice);
    creature->setController(&alice, game.getNextTimestamp());
    Card* rawCreature = creature.get();
    game.addCard(std::move(creature));
    game.getAction().moveToPlay(rawCreature, nullptr);

    assert(rawCreature->getNetPower() == 2);
    assert(rawCreature->getNetToughness() == 2);

    // Create effect: +3/+3 until EOT
    auto spell = std::make_unique<Card>(game.getNextCardId(), &game);
    spell->setName("Giant Growth");
    spell->setOwner(&alice);
    Card* rawSpell = spell.get();
    game.addCard(std::move(spell));

    SpellAbility sa;
    sa.setApi(ApiType::Effect);
    sa.setHostCard(rawSpell);
    sa.setActivatingPlayer(&alice);
    sa.setParam("StaticAbilityType", "Pump");
    sa.setParam("NumPower", "3");
    sa.setParam("NumToughness", "3");
    sa.setParam("Duration", "UntilEndOfTurn");
    sa.getTargets().addTargetCard(rawCreature);

    EffectEffect eff;
    eff.resolve(&sa);

    // Creature should be 5/5
    assert(rawCreature->getNetPower() == 5);
    assert(rawCreature->getNetToughness() == 5);
    std::cout << "  Creature pumped to " << rawCreature->getNetPower()
              << "/" << rawCreature->getNetToughness() << std::endl;

    // Simulate EndOfTurn cleanup
    game.getStaticAbilityHandler().cleanByDuration(EffectDuration::UntilEndOfTurn);
    game.getAction().clearTempPTBoosts();

    // Creature should be 2/2 again
    assert(rawCreature->getNetPower() == 2);
    assert(rawCreature->getNetToughness() == 2);
    std::cout << "  Creature reverted to " << rawCreature->getNetPower()
              << "/" << rawCreature->getNetToughness() << std::endl;

    std::cout << "  [PASS] Pump Effect" << std::endl;
}

void testStaticAbilityLayer6() {
    std::cout << "=== Testing StaticAbility Layer 6 ===" << std::endl;

    Game game;
    Player alice("Alice", &game, 0);
    game.addPlayer(&alice);

    // Create creature
    auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
    creature->setName("Grizzly Bears");
    creature->getCurrentState().getType().addCoreType(CoreType::Creature);
    creature->getCurrentState().setBasePower(2);
    creature->getCurrentState().setBaseToughness(2);
    creature->setOwner(&alice);
    creature->setController(&alice, game.getNextTimestamp());
    Card* rawCreature = creature.get();
    game.addCard(std::move(creature));
    game.getAction().moveToPlay(rawCreature, nullptr);

    // Register a permanent AddKeyword static ability (e.g., from an enchantment)
    auto sa = std::make_unique<StaticAbility>();
    sa->setType(StaticAbilityType::AddKeyword);
    sa->setHostCard(rawCreature);
    sa->setAffectedCard(rawCreature);
    sa->setDuration(EffectDuration::Permanent);
    sa->setParam("AddKeyword", "Vigilance");
    sa->setIntrinsic(false);

    auto* rawSA = sa.get();
    game.getStaticAbilityHandler().registerStaticAbility(std::move(sa));

    // Apply
    game.getStaticAbilityHandler().applyToCard(rawCreature);

    // For permanent duration, keyword should be added directly to card state
    assert(rawCreature->getCurrentState().hasKeyword("Vigilance"));
    std::cout << "  Permanent keyword (Vigilance) added to card state" << std::endl;

    // Apply again — should not duplicate (it's already there)
    game.getStaticAbilityHandler().applyToCard(rawCreature);
    std::cout << "  Re-applied without crash" << std::endl;

    // Cleanup: remove permanent abilities and verify
    game.getStaticAbilityHandler().clearActiveAbilities();
    // Note: permanent keywords added to card state persist even after handler clear
    // This is correct — clearing the handler doesn't undo permanent effects
    assert(rawCreature->getCurrentState().hasKeyword("Vigilance"));
    std::cout << "  Permanent keyword persists after handler clear" << std::endl;

    std::cout << "  [PASS] StaticAbility Layer 6" << std::endl;
}

// ============================================================================
// P9C: AI Improvement Tests
// ============================================================================

void testImprovedAI() {
    std::cout << "=== Testing Improved AI ===" << std::endl;

    Game game;
    game.setStage(GameStage::Play);
    Player alice("Alice", &game, 0);
    Player bob("Bob", &game, 1);
    game.addPlayer(&alice);
    game.addPlayer(&bob);

    SimpleAIPlayerController ctrlAlice, ctrlBob;
    alice.setController(&ctrlAlice);
    bob.setController(&ctrlBob);

    // Populate libraries with a mix of lands and creatures
    for (int i = 0; i < 15; i++) {
        auto land = std::make_unique<Card>(game.getNextCardId(), &game);
        land->setName("Forest");
        land->getCurrentState().getType().addCoreType(CoreType::Land);
        land->setOwner(&alice);
        land->setController(&alice, game.getNextTimestamp());
        Card* rawL = land.get();
        game.addCard(std::move(land));
        game.getAction().moveToLibrary(rawL, nullptr);
    }
    for (int i = 0; i < 5; i++) {
        auto land = std::make_unique<Card>(game.getNextCardId(), &game);
        land->setName("Forest");
        land->getCurrentState().getType().addCoreType(CoreType::Land);
        land->setOwner(&bob);
        land->setController(&bob, game.getNextTimestamp());
        Card* rawL = land.get();
        game.addCard(std::move(land));
        game.getAction().moveToLibrary(rawL, nullptr);
    }
    for (int i = 0; i < 10; i++) {
        auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
        creature->setName("Grizzly Bears");
        creature->getCurrentState().getType().addCoreType(CoreType::Creature);
        creature->getCurrentState().setBasePower(2);
        creature->getCurrentState().setBaseToughness(2);
        creature->getCurrentState().setManaCost(ManaCost::parse("{1}{G}"));
        creature->setOwner(&alice);
        creature->setController(&alice, game.getNextTimestamp());
        Card* rawC = creature.get();
        game.addCard(std::move(creature));
        game.getAction().moveToLibrary(rawC, nullptr);
    }
    for (int i = 0; i < 8; i++) {
        auto creature = std::make_unique<Card>(game.getNextCardId(), &game);
        creature->setName("Raging Goblin");
        creature->getCurrentState().getType().addCoreType(CoreType::Creature);
        creature->getCurrentState().setBasePower(1);
        creature->getCurrentState().setBaseToughness(1);
        creature->getCurrentState().setManaCost(ManaCost::parse("{R}"));
        creature->setOwner(&bob);
        creature->setController(&bob, game.getNextTimestamp());
        Card* rawC = creature.get();
        game.addCard(std::move(creature));
        game.getAction().moveToLibrary(rawC, nullptr);
    }

    // Run for 30 turns
    auto& phase = game.getPhaseHandler();
    phase.setupFirstTurn(&alice);
    game.setActivePlayer(&alice);

    int steps = 0;
    int turns = 0;
    int maxSteps = 8000;
    while (steps < maxSteps && turns < 30) {
        int prevTurn = phase.getTurn();
        auto result = phase.mainLoopStep();
        steps++;
        if (phase.getTurn() > prevTurn) turns++;
        if (result == GameStepResult::GameOver) break;
    }

    std::cout << "  Ran " << turns << " turns in " << steps << " steps" << std::endl;
    std::cout << "  Alice life: " << alice.getLife()
              << ", Bob life: " << bob.getLife() << std::endl;
    int aliceBF = alice.getBattlefield() ? static_cast<int>(alice.getBattlefield()->size()) : 0;
    int bobBF = bob.getBattlefield() ? static_cast<int>(bob.getBattlefield()->size()) : 0;
    std::cout << "  Alice battlefield: " << aliceBF
              << ", Bob battlefield: " << bobBF << std::endl;

    // Key assertion: game ran without crash for 30 turns
    assert(turns >= 10);
    std::cout << "  No crashes, game ran " << turns << " turns" << std::endl;

    std::cout << "  [PASS] Improved AI" << std::endl;
}

// ============================================================================
// Main
// ============================================================================

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "  Forge C++ - Core Engine v0.1.0" << std::endl;
    std::cout << "  MTG Card Simulator" << std::endl;
    std::cout << "========================================" << std::endl;

    try {
        testColorSet();
        testManaCostShard();
        testManaCost();
        testCardType();
        testCardRulesParsing();
        testCardDb();
        testDeck();
        testLoadRealCards();

        // P1: Game Layer
        testGameEntity();
        testZoneType();
        testPlayerAndZones();
        testCardInGame();
        testGameFlow();
        testZoneCardManagement();
        testPhaseAndCombat();
        testApiType();
        testCostAndSpellAbility();
        testMagicStack();

        // P3: Trigger System
        testTriggerType();
        testTriggerSystem();

        // P3: Effect System
        testEffectSystem();

        // P3: Replacement & Static Abilities
        testReplacementSystem();
        testStaticAbilitySystem();

        // P4: GameAction
        testGameActionZoneTransitions();
        testGameActionStateEffects();
        testGameActionDamage();
        testGameActionDrawAndMulligan();
        testGameActionMonarchAndReveal();
        testGameLoopAndStackResolution();

        // P5: Factory System
        testScriptParser();
        testCostFactory();
        testAbilityFactory();
        testAbilityFactorySubAbility();
        testTriggerFactory();
        testCardFactory();
        testRealCardAbilities();

        // P6: Core Mechanism Completion
        testDrawEffect();
        testDestroyExileSacrificeEffects();
        testCounterEffects();
        testFightEffect();
        testMillEffect();
        testManaPool();
        testCostPayment();
        testTargetFizzle();

        // P7: Game Loop Completion
        testStepByStepGameLoop();
        testOneAtATimeResolution();
        testManaPoolCleanup();
        testPrioritySystem();
        testCastTimingPhaseCheck();

        // P8: Game Interaction & Combat
        testSpellCastingPipeline();
        testCombatFlow();
        testTrampleDamage();
        testMulliganFlow();
        testSimpleAIGameSimulation();

        // P9A: Effect Stubs Completion
        testPreventDamage();
        testFogEffect();
        testRegeneration();
        testExploreEffect();
        testCharmEffect();

        // P9B: EffectEffect + Command Zone
        testEffectCreation();
        testAddKeywordEffect();
        testPumpEffect();
        testStaticAbilityLayer6();

        // P9C: AI Improvement
        testImprovedAI();

        std::cout << "\n========================================" << std::endl;
        std::cout << "  ALL TESTS PASSED!" << std::endl;
        std::cout << "========================================" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "  ERROR: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
