#pragma once

#include "game/trigger/TriggerType.h"
#include "game/ability/AbilityKey.h"
#include "game/ability/ApiType.h"
#include "game/spellability/SpellAbility.h"
#include "game/ZoneType.h"
#include "game/PhaseType.h"

#include <string>
#include <map>
#include <vector>
#include <set>
#include <memory>
#include <any>

namespace forge {

// Forward declarations
class Card;
class CardState;
class Game;
class Player;

// Trigger: represents a triggered ability on a card
// Maps to forge.game.trigger.Trigger (which extends TriggerReplacementBase -> CardTraitBase)
//
// Triggers have:
// - A mode (TriggerType): which event they respond to
// - Parameters from the card script
// - An overriding SpellAbility that executes when the trigger fires
// - Conditions (phase restrictions, zone requirements, game-state checks)
class Trigger {
public:
    Trigger() = default;
    virtual ~Trigger() = default;

    // Identity
    int getId() const { return id_; }
    void setId(int id) { id_ = id; }

    // Mode
    TriggerType getMode() const { return mode_; }
    void setMode(TriggerType mode) { mode_ = mode; }

    // Host card
    Card* getHostCard() const { return hostCard_; }
    void setHostCard(Card* card) { hostCard_ = card; }

    // Card state (which face this trigger belongs to)
    CardState* getCardState() const { return cardState_; }
    void setCardState(CardState* state) { cardState_ = state; }

    // Overriding ability (what executes when trigger fires)
    SpellAbility* getOverridingAbility() const { return overridingAbility_.get(); }
    void setOverridingAbility(std::unique_ptr<SpellAbility> sa);
    std::unique_ptr<SpellAbility> releaseOverridingAbility() { return std::move(overridingAbility_); }

    // Parameters (from card script)
    const std::map<std::string, std::string, std::less<>>& getParams() const { return params_; }
    void setParam(const std::string& key, const std::string& value) { params_[key] = value; }
    std::string getParam(const std::string& key) const;
    std::string getParam(const std::string& key, const std::string& defaultVal) const;
    int getIntParam(const std::string& key, int defaultVal = 0) const;
    bool hasParam(const std::string& key) const;

    // SVar references
    void setSVar(const std::string& key, const std::string& value) { svars_[key] = value; }
    std::string getSVar(const std::string& key) const;

    // Valid host zones (when the host must be in these zones for trigger to be active)
    const std::set<ZoneType>& getValidHostZones() const { return validHostZones_; }
    void setValidHostZones(const std::set<ZoneType>& zones) { validHostZones_ = zones; }
    void addValidHostZone(ZoneType z) { validHostZones_.insert(z); }
    bool hasValidHostZones() const { return !validHostZones_.empty(); }

    // Valid phases (trigger restricted to specific phases)
    const std::set<PhaseType>& getValidPhases() const { return validPhases_; }
    void setValidPhases(const std::set<PhaseType>& phases) { validPhases_ = phases; }

    // Intrinsic (part of card definition vs. granted by another effect)
    bool isIntrinsic() const { return intrinsic_; }
    void setIntrinsic(bool v) { intrinsic_ = v; }

    // Suppressed (temporarily disabled)
    bool isSuppressed() const { return suppressed_; }
    void setSuppressed(bool v) { suppressed_ = v; }

    // Optional trigger (may be declined by controller)
    bool isOptional() const { return optional_; }
    void setOptional(bool v) { optional_ = v; }

    // Static trigger (fires immediately, doesn't use stack)
    bool isStatic() const;

    // Mana ability trigger
    bool isManaAbility() const {
        return mode_ == TriggerType::TapsForMana || mode_ == TriggerType::ManaAdded;
    }

    // Whether this trigger looks back in time (fires even if host left battlefield)
    // e.g., Destroyed, Sacrificed, Exploited triggers
    bool looksBackInTime() const;

    // Triggering objects (populated during firing)
    const std::vector<std::any>& getTriggerRemembered() const { return triggerRemembered_; }
    void addTriggerRemembered(const std::any& obj) { triggerRemembered_.push_back(obj); }
    void clearTriggerRemembered() { triggerRemembered_.clear(); }

    // Spawning ability (for delayed triggers)
    SpellAbility* getSpawningAbility() const { return spawningAbility_; }
    void setSpawningAbility(SpellAbility* sa) { spawningAbility_ = sa; }

    // Activation limits
    int getActivationLimit() const { return activationLimit_; }
    void setActivationLimit(int limit) { activationLimit_ = limit; }
    int getGameActivationLimit() const { return gameActivationLimit_; }
    void setGameActivationLimit(int limit) { gameActivationLimit_ = limit; }
    int getTimesActivatedThisTurn() const { return timesActivatedThisTurn_; }
    int getTimesActivatedThisGame() const { return timesActivatedThisGame_; }
    void resetTurnActivations() { timesActivatedThisTurn_ = 0; }
    void recordActivation() { timesActivatedThisTurn_++; timesActivatedThisGame_++; }
    bool checkActivationLimit() const;

    // Description
    std::string toString() const;

    // === Abstract methods (subclasses implement these) ===

    // Test whether the trigger matches the specific event parameters
    virtual bool performTest(const RunParams& runParams) const = 0;

    // Populate the spell ability with triggering objects from runParams
    virtual void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const = 0;

    // Get important stack objects for UI display
    virtual std::string getImportantStackObjects(SpellAbility* sa) const = 0;

    // === Shared check methods ===

    // Phase check (Phase, PlayerTurn, NotPlayerTurn, OpponentTurn, etc.)
    bool phasesCheck(Game* game) const;

    // Requirements check (common conditions like Delirium, Metalcraft, etc.)
    bool requirementsCheck(Game* game) const;

    // Zone check (is host card in valid zone?)
    bool zonesCheck(ZoneType hostZone) const;

protected:
    int id_ = 0;
    TriggerType mode_ = TriggerType::Always;
    Card* hostCard_ = nullptr;
    CardState* cardState_ = nullptr;
    std::unique_ptr<SpellAbility> overridingAbility_;
    std::map<std::string, std::string, std::less<>> params_;
    std::map<std::string, std::string, std::less<>> svars_;
    std::set<ZoneType> validHostZones_;
    std::set<PhaseType> validPhases_;
    bool intrinsic_ = true;
    bool suppressed_ = false;
    bool optional_ = false;
    std::vector<std::any> triggerRemembered_;
    SpellAbility* spawningAbility_ = nullptr;
    int activationLimit_ = 0;
    int gameActivationLimit_ = 0;
    int timesActivatedThisTurn_ = 0;
    int timesActivatedThisGame_ = 0;

    static int nextId_;
};

} // namespace forge
