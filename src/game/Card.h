#pragma once

#include "game/GameEntity.h"
#include "game/CardState.h"
#include "core/CardEnums.h"
#include "game/ZoneType.h"
#include "core/PaperCard.h"
#include "game/trigger/Trigger.h"

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <set>

namespace forge {

// Forward declarations
class Game;
class Player;
class SpellAbility;
class Zone;
class PlayerZone;
class Trigger;

// Card: in-game card entity with state tracking
// Maps to forge.game.card.Card
class Card : public GameEntity {
public:
    Card(int id, Game* game);
    Card(int id, std::shared_ptr<PaperCard> paperCard, Game* game);
    ~Card() override = default;

    // GameEntity interface
    Game* getGame() override { return game_; }
    GameEntityView* getView() override; // placeholder
    int addDamageAfterPrevention(int amount, int sourceCardId, bool isCombat) override;

    // Paper card reference
    PaperCard* getPaperCard() const { return paperCard_.get(); }
    std::shared_ptr<PaperCard> getPaperCardShared() const { return paperCard_; }
    bool hasPaperCard() const { return paperCard_ != nullptr; }

    // Game piece type
    GamePieceType getGamePieceType() const { return gamePieceType_; }
    void setGamePieceType(GamePieceType type) { gamePieceType_ = type; }
    bool isToken() const { return gamePieceType_ == GamePieceType::Token; }
    bool isEffect() const { return gamePieceType_ == GamePieceType::Effect; }
    bool isCopiedSpell() const { return gamePieceType_ == GamePieceType::CopiedSpell; }

    // Owner / Controller
    Player* getOwner() const { return owner_; }
    void setOwner(Player* owner) { owner_ = owner; }

    Player* getController() const;
    void setController(Player* player, long timestamp);
    void addTempController(Player* player, long timestamp);
    void clearTempControllers();
    bool isControlledBy(Player* player) const;

    // Zone
    Zone* getZone() const { return currentZone_; }
    void setZone(Zone* zone) { currentZone_ = zone; }
    bool isInZone(ZoneType zt) const;
    bool isInPlay() const { return isInZone(ZoneType::Battlefield); }

    // State management
    CardState& getCurrentState() { return *currentState_; }
    const CardState& getCurrentState() const { return *currentState_; }
    CardStateName getCurrentStateName() const { return currentStateName_; }

    bool hasState(CardStateName name) const;
    CardState* getState(CardStateName name);
    const CardState* getState(CardStateName name) const;
    const std::map<CardStateName, std::unique_ptr<CardState>>& getStates() const { return states_; }
    void addState(CardStateName name);
    bool changeToState(CardStateName name);
    bool setState(CardStateName name);

    // Triggers
    void addTrigger(std::unique_ptr<Trigger> trigger);
    const std::vector<std::unique_ptr<Trigger>>& getTriggers() const { return triggers_; }
    void clearTriggers() { triggers_.clear(); }

    // SpellAbilities
    void addSpellAbility(std::unique_ptr<SpellAbility> sa);
    const std::vector<std::unique_ptr<SpellAbility>>& getSpellAbilities() const { return spellAbilities_; }
    int getNumSpellAbilities() const { return static_cast<int>(spellAbilities_.size()); }

    // State flags
    bool isTapped() const { return tapped_; }
    void setTapped(bool tapped) { tapped_ = tapped; }

    bool isSick() const { return sickness_; }
    void setSickness(bool sick) { sickness_ = sick; }

    bool isFaceDown() const { return faceDown_; }
    void setFaceDown(bool faceDown) { faceDown_ = faceDown; }

    bool isFlipped() const { return flipped_; }
    void setFlipped(bool flipped) { flipped_ = flipped; }

    bool isBackside() const { return backside_; }
    void setBackside(bool backside) { backside_ = backside; }

    bool isCommander() const { return commander_; }
    void setCommander(bool v) { commander_ = v; }

    bool isEmblem() const { return emblem_; }
    void setEmblem(bool v) { emblem_ = v; }

    bool isPhasedOut() const { return phasedOut_; }
    void setPhasedOut(bool phasedOut) { phasedOut_ = phasedOut; }

    bool hasSummoningSickness() const { return sickness_; }

    // Power / Toughness (current = base + counters + boosts)
    int getBasePower() const { return currentState_->getBasePower(); }
    int getBaseToughness() const { return currentState_->getBaseToughness(); }
    int getNetPower() const; // base + counters + boost
    int getNetToughness() const;
    int getLoyalty() const; // from LOYALTY counter
    int getDefense() const; // from DEFENSE counter

    // Damage
    int getDamage() const;
    void addDamage(int amount, int sourceId);
    void clearDamage() { damage_.clear(); }
    void setDamage(int amount, int sourceId) { damage_[sourceId] = amount; }
    int getMaxDamageFromSource() const;
    int getLethalDamage() const; // net toughness

    // P/T boost (layer 7c)
    void addPTBoost(int power, int toughness);
    void addPTBoost(int power, int toughness, long timestamp);
    void removePTBoost(long timestamp);
    long getLatestPTBoostTimestamp() const;

    // Counters (from GameEntity base)
    int addCounter(int type, int amount);
    int subtractCounter(int type, int amount);
    int getCounter(int type) const;

    // Card relationships
    Card* getCloneOrigin() const { return cloneOrigin_; }
    void setCloneOrigin(Card* c) { cloneOrigin_ = c; }

    Card* getEntityAttachedTo() const { return entityAttachedTo_; }
    void setEntityAttachedTo(Card* c) { entityAttachedTo_ = c; }

    Card* getPairedWith() const { return pairedWith_; }
    void setPairedWith(Card* c) { pairedWith_ = c; }

    Card* getMeldedWith() const { return meldedWith_; }
    void setMeldedWith(Card* c) { meldedWith_ = c; }

    Card* getEncoding() const { return encoding_; }
    void setEncoding(Card* c) { encoding_ = c; }

    Card* getEffectSource() const { return effectSource_; }
    void setEffectSource(Card* c) { effectSource_ = c; }

    // Linked card lists
    const std::vector<Card*>& getMergedCards() const { return mergedCards_; }
    void addMergedCard(Card* c);
    void removeMergedCard(Card* c);

    const std::vector<Card*>& getExiledCards() const { return exiledCards_; }
    void addExiledCard(Card* c);

    const std::vector<Card*>& getImprintedCards() const { return imprintedCards_; }
    void addImprintedCard(Card* c);

    const std::vector<Card*>& getEncodedCards() const { return encodedCards_; }
    void addEncodedCard(Card* c);

    // Exile info
    Card* getExiledWith() const { return exiledWith_; }
    void setExiledWith(Card* c) { exiledWith_ = c; }

    // Casting info
    Zone* getCastFrom() const { return castFrom_; }
    void setCastFrom(Zone* zone) { castFrom_ = zone; }

    // Chosen values
    const std::string& getChosenType() const { return chosenType_; }
    void setChosenType(const std::string& t) { chosenType_ = t; }

    const std::string& getChosenName() const { return chosenName_; }
    void setChosenName(const std::string& n) { chosenName_ = n; }

    int getChosenNumber() const { return chosenNumber_; }
    void setChosenNumber(int n) { chosenNumber_ = n; }

    // Text
    const std::string& getText() const { return text_; }
    void setText(const std::string& t) { text_ = t; }

    // Timestamps
    long getGameTimestamp() const { return gameTimestamp_; }
    void setGameTimestamp(long t) { gameTimestamp_ = t; }

    int getTurnInZone() const { return turnInZone_; }
    void setTurnInZone(int turn) { turnInZone_ = turn; }

    // Display
    std::string toString() const;
    bool isValid() const;

    // Compare
    bool operator<(const Card& other) const { return id_ < other.id_; }
    bool operator==(const Card& other) const { return id_ == other.id_; }

private:
    Game* game_;
    std::shared_ptr<PaperCard> paperCard_;
    GamePieceType gamePieceType_ = GamePieceType::Card;

    // Owner/Controller
    Player* owner_ = nullptr;
    Player* controller_ = nullptr;
    std::map<long, Player*> tempControllers_; // timestamp -> player
    long controllerTimestamp_ = 0;

    // Zone
    Zone* currentZone_ = nullptr;

    // State
    std::map<CardStateName, std::unique_ptr<CardState>> states_;
    CardState* currentState_ = nullptr;
    CardStateName currentStateName_ = CardStateName::Original;

    // Status flags
    bool tapped_ = false;
    bool sickness_ = false;
    bool faceDown_ = false;
    bool flipped_ = false;
    bool backside_ = false;
    bool commander_ = false;
    bool emblem_ = false;
    bool phasedOut_ = false;
    bool token_ = false;
    bool drawnThisTurn_ = false;
    bool monstrous_ = false;
    bool renowned_ = false;
    bool foretold_ = false;
    bool suspected_ = false;

    // Damage (source card ID -> amount)
    std::map<int, int> damage_;

    // Card relationships
    Card* cloneOrigin_ = nullptr;
    Card* entityAttachedTo_ = nullptr;
    Card* pairedWith_ = nullptr;
    Card* meldedWith_ = nullptr;
    Card* encoding_ = nullptr;
    Card* effectSource_ = nullptr;

    // Linked cards
    std::vector<Card*> mergedCards_;
    std::vector<Card*> exiledCards_;
    std::vector<Card*> imprintedCards_;
    std::vector<Card*> encodedCards_;
    std::vector<Card*> chosenCards_;
    std::vector<Card*> hauntedBy_;

    // Exile
    Card* exiledWith_ = nullptr;
    Player* exiledBy_ = nullptr;

    // Casting
    Zone* castFrom_ = nullptr;

    // Chosen values
    std::string chosenType_;
    std::string chosenName_;
    int chosenNumber_ = 0;
    ColorSet chosenColors_;
    Player* chosenPlayer_ = nullptr;

    // Text
    std::string text_;
    std::string overlayText_;

    // Timestamps
    long gameTimestamp_ = 0;
    long layerTimestamp_ = 0;
    int turnInZone_ = 0;

    // P/T boost table (layer 7c) - timestamp -> (power, toughness)
    std::map<long, std::pair<int, int>> ptBoosts_;

    // Triggers
    std::vector<std::unique_ptr<Trigger>> triggers_;

    // SpellAbilities
    std::vector<std::unique_ptr<SpellAbility>> spellAbilities_;
};

} // namespace forge
