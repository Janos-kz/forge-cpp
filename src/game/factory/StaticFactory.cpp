#include "game/factory/StaticFactory.h"
#include "game/factory/ScriptParser.h"
#include "game/Card.h"
#include "game/staticability/StaticAbility.h"

namespace forge {

namespace StaticFactory {

std::unique_ptr<StaticAbility> buildStaticAbility(
    const std::string& rawStr,
    Card* card,
    const std::map<std::string, std::string, std::less<>>& svars) {

    auto params = ScriptParser::parse(rawStr);
    if (params.empty()) return nullptr;

    auto sa = std::make_unique<StaticAbility>();

    // Parse ST$ type → StaticAbilityType
    std::string typeStr = ScriptParser::get(params, "st");
    if (!typeStr.empty()) {
        StaticAbilityType st = parseStaticAbilityType(typeStr);
        sa->setType(st);
    }

    // Set host card
    sa->setHostCard(card);

    // Copy all params
    for (const auto& [k, v] : params) {
        sa->setParam(k, v);
    }

    return sa;
}

} // namespace StaticFactory
} // namespace forge
