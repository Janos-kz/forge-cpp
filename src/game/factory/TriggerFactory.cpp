#include "game/factory/TriggerFactory.h"
#include "game/factory/ScriptParser.h"
#include "game/factory/AbilityFactory.h"
#include "game/Card.h"
#include "game/trigger/Trigger.h"
#include "game/trigger/TriggerType.h"
#include "game/trigger/TriggerChangesZone.h"
#include "game/trigger/Triggers.h"
#include "game/ZoneType.h"
#include "game/PhaseType.h"
#include "util/TextUtil.h"

namespace forge {

namespace TriggerFactory {

namespace {

// Create the correct Trigger subclass based on TriggerType
std::unique_ptr<Trigger> createTriggerForType(TriggerType mode) {
    switch (mode) {
        case TriggerType::ChangesZone:
        case TriggerType::ChangesZoneAll:
            return std::make_unique<TriggerChangesZone>();

        case TriggerType::SpellCast:
        case TriggerType::SpellCopy:
        case TriggerType::SpellAbilityCast:
        case TriggerType::SpellAbilityCopy:
        case TriggerType::SpellCastOrCopy:
        case TriggerType::AbilityCast:
        case TriggerType::AbilityResolves:
        case TriggerType::Countered:
            return std::make_unique<TriggerSpellAbilityCastOrCopy>();

        case TriggerType::Attacks:
        case TriggerType::AttackersDeclared:
        case TriggerType::AttackersDeclaredOneTarget:
            return std::make_unique<TriggerAttacks>();

        case TriggerType::DamageDone:
        case TriggerType::DamageDoneOnce:
        case TriggerType::DamageDoneOnceByController:
        case TriggerType::DamageAll:
        case TriggerType::DamageDealtOnce:
        case TriggerType::DamagePreventedOnce:
        case TriggerType::ExcessDamage:
        case TriggerType::ExcessDamageAll:
            return std::make_unique<TriggerDamageDone>();

        case TriggerType::LifeGained:
        case TriggerType::LifeLost:
        case TriggerType::LifeLostAll:
        case TriggerType::PayLife:
            return std::make_unique<TriggerLifeGained>();

        case TriggerType::Destroyed:
        case TriggerType::Sacrificed:
        case TriggerType::SacrificedOnce:
        case TriggerType::Exiled:
        case TriggerType::Discarded:
            return std::make_unique<TriggerDestroyed>();

        case TriggerType::Phase:
        case TriggerType::TurnBegin:
        case TriggerType::LandPlayed:
            return std::make_unique<TriggerPhase>();

        case TriggerType::Drawn:
        case TriggerType::Milled:
            return std::make_unique<TriggerDrawn>();

        case TriggerType::Taps:
        case TriggerType::TapAll:
        case TriggerType::TapsForMana:
            return std::make_unique<TriggerTaps>();

        case TriggerType::Untaps:
        case TriggerType::UntapAll:
            return std::make_unique<TriggerUntaps>();

        case TriggerType::TokenCreated:
        case TriggerType::TokenCreatedOnce:
            return std::make_unique<TriggerTokenCreated>();

        case TriggerType::BecomeMonarch:
        case TriggerType::TakesInitiative:
            return std::make_unique<TriggerBecomeMonarch>();

        case TriggerType::Explores:
            return std::make_unique<TriggerExplores>();

        case TriggerType::Scry:
        case TriggerType::Surveil:
            return std::make_unique<TriggerScry>();

        case TriggerType::Transformed:
        case TriggerType::FlippedCoin:
            return std::make_unique<TriggerTransformed>();

        case TriggerType::CounterAdded:
        case TriggerType::CounterAddedOnce:
        case TriggerType::CounterRemoved:
            return std::make_unique<TriggerCounterAdded>();

        case TriggerType::Fight:
        case TriggerType::FightOnce:
            return std::make_unique<TriggerFight>();

        default:
            // Fallback: use TriggerAlways for unhandled types
            return std::make_unique<TriggerAlways>();
    }
}

// Parse a comma-separated zone list into a set of ZoneTypes
std::set<ZoneType> parseZoneList(const std::string& zoneStr) {
    std::set<ZoneType> zones;
    auto parts = TextUtil::split(zoneStr, ',');
    for (const auto& p : parts) {
        std::string trimmed = TextUtil::trim(p);
        if (trimmed.empty()) continue;
        ZoneType zt = parseZoneType(trimmed);
        if (zt != ZoneType::COUNT) {
            zones.insert(zt);
        }
    }
    return zones;
}

// Parse a comma-separated phase list into a set of PhaseTypes
std::set<PhaseType> parsePhaseList(const std::string& phaseStr) {
    std::set<PhaseType> phases;
    auto parts = TextUtil::split(phaseStr, ',');
    for (const auto& p : parts) {
        std::string trimmed = TextUtil::trim(p);
        if (trimmed.empty()) continue;
        PhaseType pt = parsePhaseType(trimmed);
        if (pt != PhaseType::COUNT) {
            phases.insert(pt);
        }
    }
    return phases;
}

// Case-insensitive SVar lookup
std::string lookupSVar(const std::string& name,
                       const std::map<std::string, std::string, std::less<>>& svars) {
    std::string key = TextUtil::toLowerCase(name);
    for (const auto& [k, v] : svars) {
        if (TextUtil::toLowerCase(k) == key) {
            return v;
        }
    }
    return "";
}

} // anonymous namespace

std::unique_ptr<Trigger> buildTrigger(
    const std::string& rawStr,
    Card* card,
    const std::map<std::string, std::string, std::less<>>& svars) {

    auto params = ScriptParser::parse(rawStr);
    if (params.empty()) return nullptr;

    // Get Mode
    std::string modeStr = ScriptParser::get(params, "mode");
    if (modeStr.empty()) return nullptr;

    // Parse TriggerType
    TriggerType mode = parseTriggerType(modeStr);

    // Create correct subclass
    auto trigger = createTriggerForType(mode);
    if (!trigger) return nullptr;

    // Set mode
    trigger->setMode(mode);

    // Set host card
    trigger->setHostCard(card);

    // Copy all params to trigger
    for (const auto& [k, v] : params) {
        trigger->setParam(k, v);
    }

    // Copy SVars to trigger
    for (const auto& [k, v] : svars) {
        trigger->setSVar(k, v);
    }

    // Parse TriggerZones
    std::string triggerZones = ScriptParser::get(params, "triggerzones");
    if (!triggerZones.empty()) {
        auto zones = parseZoneList(triggerZones);
        trigger->setValidHostZones(zones);
    }

    // Parse Phase restriction
    std::string phaseStr = ScriptParser::get(params, "phase");
    if (!phaseStr.empty()) {
        auto phases = parsePhaseList(phaseStr);
        trigger->setValidPhases(phases);
    }

    // Optional trigger
    if (ScriptParser::hasKey(params, "optional")) {
        trigger->setOptional(true);
    }

    // Resolve Execute$ → overridingAbility via SVar chain
    std::string executeName = ScriptParser::get(params, "execute");
    if (!executeName.empty()) {
        auto sa = AbilityFactory::resolveSVarAbility(executeName, card, svars);
        if (sa) {
            sa->setSpellAbilityType(SpellAbilityType::AbilityTriggered);
            trigger->setOverridingAbility(std::move(sa));
        }
    }

    return trigger;
}

} // namespace TriggerFactory
} // namespace forge
