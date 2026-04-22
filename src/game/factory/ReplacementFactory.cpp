#include "game/factory/ReplacementFactory.h"
#include "game/factory/ScriptParser.h"
#include "game/factory/AbilityFactory.h"
#include "game/Card.h"
#include "game/replacement/ReplacementEffect.h"
#include "game/replacement/ReplacementType.h"

namespace forge {

namespace ReplacementFactory {

std::unique_ptr<ReplacementEffect> buildReplacement(
    const std::string& rawStr,
    Card* card,
    const std::map<std::string, std::string, std::less<>>& svars) {

    auto params = ScriptParser::parse(rawStr);
    if (params.empty()) return nullptr;

    auto re = std::make_unique<ReplacementEffect>();

    // Parse Event$ → ReplacementType
    std::string eventStr = ScriptParser::get(params, "event");
    if (!eventStr.empty()) {
        ReplacementType rt = parseReplacementType(eventStr);
        re->setReplacementType(rt);
    }

    // Set host card
    re->setHostCard(card);

    // Copy all params
    for (const auto& [k, v] : params) {
        re->setParam(k, v);
    }

    // Copy SVars
    for (const auto& [k, v] : svars) {
        // ReplacementEffect doesn't have setSVar, store in params instead
    }

    return re;
}

} // namespace ReplacementFactory
} // namespace forge
