#include "game/factory/AbilityFactory.h"
#include "game/factory/ScriptParser.h"
#include "game/factory/CostFactory.h"
#include "game/Card.h"
#include "game/spellability/SpellAbility.h"
#include "game/ability/ApiType.h"
#include "game/ability/EffectRegistry.h"
#include "util/TextUtil.h"

namespace forge {

namespace AbilityFactory {

namespace {

// Detect the ability record type from parsed params
// Returns: "sp", "ab", "db", "st", or first key found
std::string detectPrefix(const std::unordered_map<std::string, std::string>& params) {
    if (params.count("sp") > 0) return "sp";
    if (params.count("ab") > 0) return "ab";
    if (params.count("db") > 0) return "db";
    if (params.count("st") > 0) return "st";
    if (params.count("draw") > 0) return "draw";
    if (params.count("mill") > 0) return "mill";
    if (params.count("token") > 0) return "token";
    if (params.count("sacrifice") > 0) return "sacrifice";
    if (params.count("destroy") > 0) return "destroy";
    if (params.count("exile") > 0) return "exile";
    if (params.count("gainlife") > 0) return "gainlife";
    if (params.count("loselife") > 0) return "loselife";
    if (params.count("scry") > 0) return "scry";
    if (params.count("explore") > 0) return "explore";
    if (params.count("fight") > 0) return "fight";
    if (params.count("pump") > 0) return "pump";
    if (params.count("changecounters") > 0) return "changecounters";
    if (params.count("counter") > 0) return "counter";
    if (params.count("mana") > 0) return "mana";
    if (params.count("charm") > 0) return "charm";
    if (params.count("reveal") > 0) return "reveal";
    if (params.count("protection") > 0) return "protection";
    if (params.count("fog") > 0) return "fog";
    if (params.count("regenerate") > 0) return "regenerate";
    if (params.count("clone") > 0) return "clone";
    if (params.count("gaincontrol") > 0) return "gaincontrol";
    if (params.count("setlife") > 0) return "setlife";
    if (params.count("preventdamage") > 0) return "preventdamage";
    if (params.count("peekandreveal") > 0) return "peekandreveal";
    if (params.count("immediate") > 0) return "immediate";
    // Fallback: return first key
    if (!params.empty()) return params.begin()->first;
    return "";
}

// Map prefix to SpellAbilityType
SpellAbilityType prefixToSaType(const std::string& prefix) {
    if (prefix == "sp") return SpellAbilityType::Spell;
    if (prefix == "ab") return SpellAbilityType::AbilityActivated;
    if (prefix == "db") return SpellAbilityType::SubAbility;
    if (prefix == "st") return SpellAbilityType::AbilityStatic;
    if (prefix == "draw") return SpellAbilityType::AbilityActivated;
    return SpellAbilityType::Ability;
}

// Map prefix to ApiType
ApiType prefixToApiType(const std::string& prefix, const std::string& value) {
    // Try prefix-based parsing (e.g., "DB" → ApiType::DealDamage)
    ApiType api = parseApiType(prefix);

    // SP$ is a generic spell prefix — the actual API is in the value
    if (prefix == "sp" || api == ApiType::Effect) {
        // Try value-based parsing (e.g., "DealDamage" → ApiType::DealDamage)
        ApiType valueApi = parseApiType(TextUtil::trim(value));
        if (valueApi != ApiType::Effect) return valueApi;
        return api; // fallback to prefix result
    }

    return api;
}

void copyParamsToSA(SpellAbility* sa,
                    const std::unordered_map<std::string, std::string>& params) {
    for (const auto& [k, v] : params) {
        sa->setParam(k, v);
    }
}

} // anonymous namespace

std::unique_ptr<SpellAbility> resolveSVarAbility(
    const std::string& svarName,
    Card* card,
    const std::map<std::string, std::string, std::less<>>& svars,
    int depth) {
    if (depth > 5 || svarName.empty()) return nullptr;

    // Look up the SVar value (case-insensitive lookup)
    std::string key = TextUtil::toLowerCase(svarName);
    std::string value;
    for (const auto& [k, v] : svars) {
        if (TextUtil::toLowerCase(k) == key) {
            value = v;
            break;
        }
    }
    if (value.empty()) return nullptr;

    // Check for SVar chain: value might be another SVar name (not an ability string)
    // An ability string contains "$" (e.g., "DB$ GainLife | LifeAmount$ 3")
    if (value.find('$') == std::string::npos) {
        // It's a reference to another SVar
        return resolveSVarAbility(value, card, svars, depth + 1);
    }

    // Parse as ability string
    return buildAbility(value, card, svars);
}

std::unique_ptr<SpellAbility> buildAbilityFromParams(
    const std::unordered_map<std::string, std::string>& params,
    Card* card,
    const std::map<std::string, std::string, std::less<>>& svars) {
    if (params.empty()) return nullptr;

    // Detect prefix
    std::string prefix = detectPrefix(params);
    if (prefix.empty()) return nullptr;

    // Get the API value (the value after the prefix$)
    std::string apiValue = ScriptParser::get(params, prefix);

    // Create SpellAbility
    auto sa = std::make_unique<SpellAbility>();

    // Set SpellAbilityType
    SpellAbilityType saType = prefixToSaType(prefix);
    sa->setSpellAbilityType(saType);

    // Set ApiType
    ApiType api = prefixToApiType(prefix, apiValue);
    sa->setApi(api);

    // Set host card
    sa->setHostCard(card);

    // Parse and set cost
    std::string costStr = ScriptParser::get(params, "cost");
    if (!costStr.empty()) {
        Cost cost = CostFactory::buildCost(costStr);
        sa->setPayCosts(cost);
    } else if (saType == SpellAbilityType::Spell && card) {
        // Use card's mana cost for spells
        const auto* state = &card->getCurrentState();
        sa->setPayCosts(Cost());
        sa->getPayCosts().setManaCost(state->getManaCost());
    }

    // Copy all params to SA
    copyParamsToSA(sa.get(), params);

    // Set targeting
    if (ScriptParser::hasKey(params, "validtgts") || ScriptParser::hasKey(params, "defined")) {
        sa->setUsesTargeting(true);
    }

    // Set description
    std::string desc = ScriptParser::get(params, "spelldescription");
    if (!desc.empty()) {
        sa->setDescription(desc);
        // Replace CARDNAME with actual card name
        if (card) {
            std::string name = card->getName();
            size_t pos;
            while ((pos = desc.find("CARDNAME")) != std::string::npos) {
                desc.replace(pos, 8, name);
            }
            sa->setStackDescription(desc);
        }
    }

    // Resolve SubAbility via SVar chain
    std::string subAbilityName = ScriptParser::get(params, "subability");
    if (!subAbilityName.empty()) {
        auto subSa = resolveSVarAbility(subAbilityName, card, svars);
        if (subSa) {
            subSa->setSpellAbilityType(SpellAbilityType::SubAbility);
            sa->setSubAbility(std::move(subSa));
        }
    }

    // Copy relevant SVars to the SpellAbility
    for (const auto& [k, v] : svars) {
        sa->setSVar(k, v);
    }

    return sa;
}

std::unique_ptr<SpellAbility> buildAbility(
    const std::string& rawStr,
    Card* card,
    const std::map<std::string, std::string, std::less<>>& svars) {
    auto params = ScriptParser::parse(rawStr);
    return buildAbilityFromParams(params, card, svars);
}

} // namespace AbilityFactory
} // namespace forge
