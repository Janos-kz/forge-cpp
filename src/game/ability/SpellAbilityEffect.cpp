#include "game/ability/SpellAbilityEffect.h"
#include "game/spellability/SpellAbility.h"

namespace forge {

std::string SpellAbilityEffect::getStackDescription(SpellAbility* sa) const {
    if (!sa) return "";
    const auto& desc = sa->getDescription();
    return desc.empty() ? apiTypeToString(getApiType()) : desc;
}

int SpellAbilityEffect::getIntParam(const SpellAbility* sa, const std::string& key, int defaultVal) {
    return sa ? sa->getIntParam(key, defaultVal) : defaultVal;
}

} // namespace forge
