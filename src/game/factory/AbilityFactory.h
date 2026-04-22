#pragma once

#include "game/ability/ApiType.h"

#include <map>
#include <memory>
#include <string>
#include <unordered_map>

namespace forge {

class Card;
class SpellAbility;

// AbilityFactory: parse ability strings into SpellAbility objects
// Handles SP$ (spell), AB$ (activated), DB$ (sub-ability), ST$ (static) prefixes
namespace AbilityFactory {

// Build a SpellAbility from a raw ability string
// svars: the card's SVar map for resolving SubAbility/Execute references
std::unique_ptr<SpellAbility> buildAbility(
    const std::string& rawStr,
    Card* card,
    const std::map<std::string, std::string, std::less<>>& svars);

// Build a SpellAbility from pre-parsed params (used internally and by TriggerFactory)
std::unique_ptr<SpellAbility> buildAbilityFromParams(
    const std::unordered_map<std::string, std::string>& params,
    Card* card,
    const std::map<std::string, std::string, std::less<>>& svars);

// Resolve an SVar chain: look up name in svars, parse the result as an ability
std::unique_ptr<SpellAbility> resolveSVarAbility(
    const std::string& svarName,
    Card* card,
    const std::map<std::string, std::string, std::less<>>& svars,
    int depth = 0);

} // namespace AbilityFactory
} // namespace forge
