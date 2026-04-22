#pragma once

#include "game/replacement/ReplacementType.h"
#include "game/ability/AbilityKey.h"
#include "game/ability/ApiType.h"
#include "game/spellability/SpellAbility.h"
#include "game/ZoneType.h"

#include <string>
#include <map>
#include <vector>
#include <set>
#include <memory>

namespace forge {

// Forward declarations
class Card;
class CardState;
class Game;
class Player;

// ReplacementResult: what a replacement effect decides to do
// Maps to forge.game.replacement.ReplacementResult
enum class ReplacementResult {
    NotReplaced,     // Do not replace, let the event happen normally
    Replaced,        // Event was replaced (don't apply original event)
    Updated,         // Event parameters were modified but event still happens
    Skipped          // Event is skipped entirely
};

// ReplacementEffect: replaces a game event with a different outcome
// "If CARDNAME would be put into a graveyard from anywhere, exile it instead"
// Maps to forge.game.replacement.ReplacementEffect
//
// Shares the same base (TriggerReplacementBase in Java) as Trigger.
// Key difference: replacement effects modify/cancel events BEFORE they happen,
// while triggers fire AFTER events happen.
class ReplacementEffect {
public:
    ReplacementEffect() = default;
    virtual ~ReplacementEffect() = default;

    // Identity
    int getId() const { return id_; }
    void setId(int id) { id_ = id; }

    // Type
    ReplacementType getReplacementType() const { return type_; }
    void setReplacementType(ReplacementType type) { type_ = type; }

    // Host card
    Card* getHostCard() const { return hostCard_; }
    void setHostCard(Card* card) { hostCard_ = card; }

    // Card state
    CardState* getCardState() const { return cardState_; }
    void setCardState(CardState* state) { cardState_ = state; }

    // Overriding ability
    SpellAbility* getOverridingAbility() const { return overridingAbility_.get(); }
    void setOverridingAbility(std::unique_ptr<SpellAbility> sa) { overridingAbility_ = std::move(sa); }

    // Parameters
    const std::map<std::string, std::string, std::less<>>& getParams() const { return params_; }
    void setParam(const std::string& key, const std::string& value) { params_[key] = value; }
    std::string getParam(const std::string& key) const;
    std::string getParam(const std::string& key, const std::string& defaultVal) const;
    int getIntParam(const std::string& key, int defaultVal = 0) const;
    bool hasParam(const std::string& key) const;

    // Valid host zones
    const std::set<ZoneType>& getValidHostZones() const { return validHostZones_; }
    void setValidHostZones(const std::set<ZoneType>& zones) { validHostZones_ = zones; }

    // Intrinsic
    bool isIntrinsic() const { return intrinsic_; }
    void setIntrinsic(bool v) { intrinsic_ = v; }

    // Suppressed
    bool isSuppressed() const { return suppressed_; }
    void setSuppressed(bool v) { suppressed_ = v; }

    // Optional
    bool isOptional() const { return hasParam("Optional"); }

    // Active
    bool isActive() const { return active_; }
    void setActive(bool v) { active_ = v; }

    // Check if this replacement can apply to the event
    virtual bool canApply(const RunParams& runParams) const;

    // Apply the replacement and return the result
    virtual ReplacementResult apply(RunParams& runParams) const;

    // Description
    std::string toString() const;

    // Zone check
    bool zonesCheck(ZoneType hostZone) const;

private:
    int id_ = 0;
    ReplacementType type_ = ReplacementType::Move;
    Card* hostCard_ = nullptr;
    CardState* cardState_ = nullptr;
    std::unique_ptr<SpellAbility> overridingAbility_;
    std::map<std::string, std::string, std::less<>> params_;
    std::set<ZoneType> validHostZones_;
    bool intrinsic_ = true;
    bool suppressed_ = false;
    bool active_ = true;

    static int nextId_;
};

} // namespace forge
