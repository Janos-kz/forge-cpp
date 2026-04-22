#include "core/CardEnums.h"
#include "util/TextUtil.h"

namespace forge {

CardSplitType parseSplitType(const std::string& s) {
    std::string lower = TextUtil::toLowerCase(s);

    if (lower == "transform" || lower == "doublefaced")   return CardSplitType::Transform;
    if (lower == "meld")       return CardSplitType::Meld;
    if (lower == "split")      return CardSplitType::Split;
    if (lower == "flip")       return CardSplitType::Flip;
    if (lower == "adventure")  return CardSplitType::Adventure;
    if (lower == "omen")       return CardSplitType::Omen;
    if (lower == "modal" || lower == "modaldfc") return CardSplitType::Modal;
    if (lower == "prepare")    return CardSplitType::Prepare;
    if (lower == "specialize") return CardSplitType::Specialize;
    if (lower == "reversible") return CardSplitType::Reversible;

    return CardSplitType::None;
}

std::string splitTypeToString(CardSplitType t) {
    switch (t) {
        case CardSplitType::None:       return "None";
        case CardSplitType::Transform:  return "Transform";
        case CardSplitType::Meld:       return "Meld";
        case CardSplitType::Split:      return "Split";
        case CardSplitType::Flip:       return "Flip";
        case CardSplitType::Adventure:  return "Adventure";
        case CardSplitType::Omen:       return "Omen";
        case CardSplitType::Modal:      return "Modal";
        case CardSplitType::Prepare:    return "Prepare";
        case CardSplitType::Specialize: return "Specialize";
        case CardSplitType::Reversible: return "Reversible";
        default:                        return "Unknown";
    }
}

std::string cardStateNameToString(CardStateName s) {
    switch (s) {
        case CardStateName::Original:       return "Original";
        case CardStateName::FaceDown:       return "FaceDown";
        case CardStateName::Flipped:        return "Flipped";
        case CardStateName::Backside:       return "Backside";
        case CardStateName::Meld:           return "Meld";
        case CardStateName::LeftSplit:      return "LeftSplit";
        case CardStateName::RightSplit:     return "RightSplit";
        case CardStateName::Secondary:      return "Secondary";
        case CardStateName::PreparedSpell:  return "PreparedSpell";
        case CardStateName::EmptyRoom:      return "EmptyRoom";
        case CardStateName::SpecializeW:    return "SpecializeW";
        case CardStateName::SpecializeU:    return "SpecializeU";
        case CardStateName::SpecializeB:    return "SpecializeB";
        case CardStateName::SpecializeR:    return "SpecializeR";
        case CardStateName::SpecializeG:    return "SpecializeG";
        case CardStateName::Count:          return "Count";
        default:                            return "Unknown";
    }
}

} // namespace forge
