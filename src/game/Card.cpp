#include "game/Card.h"
#include "game/Game.h"
#include "game/Player.h"
#include "game/Zone.h"
#include "game/CounterType.h"
#include "game/spellability/SpellAbility.h"

namespace forge {

// ============================================================================
// Constructors
// ============================================================================

Card::Card(int id, Game* game)
    : game_(game) {
    id_ = id;
    // Create default Original state
    addState(CardStateName::Original);
    currentState_ = states_[CardStateName::Original].get();
}

Card::Card(int id, std::shared_ptr<PaperCard> paperCard, Game* game)
    : game_(game), paperCard_(paperCard) {
    id_ = id;
    name_ = paperCard->getName();

    // Initialize Original state from paper card rules
    addState(CardStateName::Original);
    CardState& origState = *states_[CardStateName::Original];

    if (paperCard->getRules()) {
        const auto& mainPart = paperCard->getRules()->getMainPart();
        origState.setName(paperCard->getRules()->getName());
        origState.setType(mainPart.getType());
        origState.setManaCost(mainPart.getManaCost());
        origState.setColor(paperCard->getRules()->getColor());
        origState.setOracleText(mainPart.getOracleText());
        origState.setFlavorName(mainPart.getFlavorName());

        if (!mainPart.getPower().empty()) {
            origState.setBasePowerString(mainPart.getPower());
            try { origState.setBasePower(std::stoi(mainPart.getPower())); }
            catch (...) {}
        }
        if (!mainPart.getToughness().empty()) {
            origState.setBaseToughnessString(mainPart.getToughness());
            try { origState.setBaseToughness(std::stoi(mainPart.getToughness())); }
            catch (...) {}
        }
        origState.setBaseLoyalty(mainPart.getInitialLoyalty());
        origState.setBaseDefense(mainPart.getDefense());

        for (const auto& kw : mainPart.getKeywords()) {
            origState.addKeyword(kw);
        }
        for (const auto& ab : mainPart.getAbilities()) {
            origState.addAbility(ab);
        }
        for (const auto& t : mainPart.getTriggers()) {
            origState.addTrigger(t);
        }
        for (const auto& s : mainPart.getStaticAbilities()) {
            origState.addStaticAbility(s);
        }
        for (const auto& r : mainPart.getReplacements()) {
            origState.addReplacementEffect(r);
        }
        for (const auto& [svarName, svarVal] : mainPart.getSVars()) {
            origState.setSVar(svarName, svarVal);
        }

        origState.setImageKey(paperCard->getImageKey());
        origState.setRarity(paperCard->getRules()->getRarity());
        origState.setSetCode(paperCard->getEdition());

        // If multi-faced, create backside state
        if (paperCard->getRules()->isMultiFaced()) {
            auto splitType = paperCard->getRules()->getSplitType();
            CardStateName backName = CardStateName::Backside;
            if (splitType == CardSplitType::Flip) backName = CardStateName::Flipped;
            else if (splitType == CardSplitType::Split) backName = CardStateName::RightSplit;
            else if (splitType == CardSplitType::Adventure || splitType == CardSplitType::Omen)
                backName = CardStateName::Secondary;

            addState(backName);
            const auto& otherPart = paperCard->getRules()->getOtherPart();
            CardState& backState = *states_[backName];
            backState.setName(otherPart.getName());
            backState.setType(otherPart.getType());
            backState.setManaCost(otherPart.getManaCost());

            if (otherPart.hasExplicitColor()) {
                backState.setColor(otherPart.getColor());
            }

            if (!otherPart.getPower().empty()) {
                backState.setBasePowerString(otherPart.getPower());
                try { backState.setBasePower(std::stoi(otherPart.getPower())); }
                catch (...) {}
            }
            if (!otherPart.getToughness().empty()) {
                backState.setBaseToughnessString(otherPart.getToughness());
                try { backState.setBaseToughness(std::stoi(otherPart.getToughness())); }
                catch (...) {}
            }
            backState.setBaseLoyalty(otherPart.getInitialLoyalty());
            backState.setBaseDefense(otherPart.getDefense());

            for (const auto& kw : otherPart.getKeywords()) {
                backState.addKeyword(kw);
            }
            for (const auto& ab : otherPart.getAbilities()) {
                backState.addAbility(ab);
            }
            for (const auto& t : otherPart.getTriggers()) {
                backState.addTrigger(t);
            }
            for (const auto& [svarName, svarVal] : otherPart.getSVars()) {
                backState.setSVar(svarName, svarVal);
            }
        }
    } else {
        origState.setName(paperCard->getName());
    }

    currentState_ = states_[CardStateName::Original].get();
}

// ============================================================================
// GameEntity interface
// ============================================================================

GameEntityView* Card::getView() {
    return nullptr; // placeholder
}

int Card::addDamageAfterPrevention(int amount, int sourceCardId, bool isCombat) {
    damage_[sourceCardId] += amount;
    return amount;
}

// ============================================================================
// Controller
// ============================================================================

Player* Card::getController() const {
    // Check temp controllers (latest timestamp wins)
    if (!tempControllers_.empty()) {
        return tempControllers_.rbegin()->second;
    }
    return controller_ ? controller_ : owner_;
}

void Card::setController(Player* player, long timestamp) {
    controller_ = player;
    controllerTimestamp_ = timestamp;
}

void Card::addTempController(Player* player, long timestamp) {
    tempControllers_[timestamp] = player;
}

void Card::clearTempControllers() {
    tempControllers_.clear();
}

bool Card::isControlledBy(Player* player) const {
    return getController() == player;
}

// ============================================================================
// Zone
// ============================================================================

bool Card::isInZone(ZoneType zt) const {
    return currentZone_ && currentZone_->getZoneType() == zt;
}

// ============================================================================
// State management
// ============================================================================

void Card::addState(CardStateName name) {
    if (states_.count(name)) return;
    states_[name] = std::make_unique<CardState>(this, name);
}

bool Card::hasState(CardStateName name) const {
    return states_.count(name) > 0;
}

CardState* Card::getState(CardStateName name) {
    auto it = states_.find(name);
    return (it != states_.end()) ? it->second.get() : nullptr;
}

const CardState* Card::getState(CardStateName name) const {
    auto it = states_.find(name);
    return (it != states_.end()) ? it->second.get() : nullptr;
}

bool Card::changeToState(CardStateName name) {
    return setState(name);
}

bool Card::setState(CardStateName name) {
    auto it = states_.find(name);
    if (it == states_.end()) return false;

    currentState_ = it->second.get();
    currentStateName_ = name;
    name_ = currentState_->getName();

    // Update type cache
    // Future: call updateTypeCache()

    return true;
}

// ============================================================================
// Power / Toughness
// ============================================================================

int Card::getNetPower() const {
    int power = currentState_->getBasePower();
    // Add P/T counter modifiers
    for (const auto& [type, amount] : counters_) {
        power += CounterType::getPowerModifier(type) * amount;
    }
    // Add boosts (layer 7c) - latest timestamp wins
    for (const auto& [timestamp, pt] : ptBoosts_) {
        power += pt.first;
    }
    return power;
}

int Card::getNetToughness() const {
    int toughness = currentState_->getBaseToughness();
    for (const auto& [type, amount] : counters_) {
        toughness += CounterType::getToughnessModifier(type) * amount;
    }
    for (const auto& [timestamp, pt] : ptBoosts_) {
        toughness += pt.second;
    }
    return toughness;
}

int Card::getLoyalty() const {
    return getCounters(CounterType::LOYALTY);
}

int Card::getDefense() const {
    return getCounters(CounterType::DEFENSE);
}

// ============================================================================
// Damage
// ============================================================================

int Card::getDamage() const {
    int total = 0;
    for (const auto& [id, amount] : damage_) {
        total += amount;
    }
    return total;
}

void Card::addDamage(int amount, int sourceId) {
    damage_[sourceId] += amount;
}

int Card::getMaxDamageFromSource() const {
    int max = 0;
    for (const auto& [id, amount] : damage_) {
        if (amount > max) max = amount;
    }
    return max;
}

int Card::getLethalDamage() const {
    return getNetToughness();
}

// ============================================================================
// P/T Boost (layer 7c)
// ============================================================================

void Card::addPTBoost(int power, int toughness) {
    long ts = game_ ? game_->getNextTimestamp() : 0;
    ptBoosts_[ts] = {power, toughness};
}

void Card::addPTBoost(int power, int toughness, long timestamp) {
    ptBoosts_[timestamp] = {power, toughness};
}

void Card::removePTBoost(long timestamp) {
    ptBoosts_.erase(timestamp);
}

long Card::getLatestPTBoostTimestamp() const {
    if (ptBoosts_.empty()) return 0;
    return ptBoosts_.rbegin()->first;
}

// ============================================================================
// Counters
// ============================================================================

int Card::addCounter(int type, int amount) {
    counters_[type] += amount;
    return counters_[type];
}

int Card::subtractCounter(int type, int amount) {
    auto it = counters_.find(type);
    if (it == counters_.end()) return 0;
    it->second -= amount;
    int result = it->second;
    if (result <= 0) {
        counters_.erase(it);
        return 0;
    }
    return result;
}

int Card::getCounter(int type) const {
    auto it = counters_.find(type);
    return (it != counters_.end()) ? it->second : 0;
}

// ============================================================================
// Card relationships
// ============================================================================

void Card::addMergedCard(Card* c) {
    mergedCards_.push_back(c);
}

void Card::removeMergedCard(Card* c) {
    auto it = std::find(mergedCards_.begin(), mergedCards_.end(), c);
    if (it != mergedCards_.end()) {
        mergedCards_.erase(it);
    }
}

void Card::addExiledCard(Card* c) {
    exiledCards_.push_back(c);
}

void Card::addImprintedCard(Card* c) {
    imprintedCards_.push_back(c);
}

void Card::addEncodedCard(Card* c) {
    encodedCards_.push_back(c);
}

// ============================================================================
// Display
// ============================================================================

bool Card::isValid() const {
    return game_ != nullptr;
}

std::string Card::toString() const {
    std::string result = name_ + " (id=" + std::to_string(id_) + ")";
    if (currentState_) {
        result += " " + currentState_->getType().toString();
        if (currentState_->hasPT()) {
            result += " " + std::to_string(getNetPower()) + "/" + std::to_string(getNetToughness());
        }
    }
    if (tapped_) result += " [T]";
    if (faceDown_) result += " [FD]";
    if (phasedOut_) result += " [PO]";
    return result;
}

// ============================================================================
// Triggers
// ============================================================================

void Card::addTrigger(std::unique_ptr<Trigger> trigger) {
    if (trigger) {
        trigger->setHostCard(this);
        triggers_.push_back(std::move(trigger));
    }
}

// ============================================================================
// SpellAbilities
// ============================================================================

void Card::addSpellAbility(std::unique_ptr<SpellAbility> sa) {
    if (sa) {
        sa->setHostCard(this);
        spellAbilities_.push_back(std::move(sa));
    }
}

} // namespace forge
