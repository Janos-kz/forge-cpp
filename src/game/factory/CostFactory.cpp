#include "game/factory/CostFactory.h"
#include "core/ManaCost.h"
#include "util/TextUtil.h"

#include <sstream>

namespace forge {

namespace CostFactory {

namespace {

// Parse content between < and >: "1/Creature" → {"1", "Creature"}
void parseAngleBracket(const std::string& content, std::string& amount, std::string& type) {
    auto slashPos = content.find('/');
    if (slashPos != std::string::npos) {
        amount = TextUtil::trim(content.substr(0, slashPos));
        type = TextUtil::trim(content.substr(slashPos + 1));
    } else {
        amount = TextUtil::trim(content);
        type.clear();
    }
}

// Parse angle bracket syntax: "Sac<1/Creature>" → true, sets costType, amount, cardType
bool parseAngleCost(const std::string& token, CostPartType& costType,
                    std::string& amount, std::string& cardType) {
    auto openPos = token.find('<');
    auto closePos = token.find('>');
    if (openPos == std::string::npos || closePos == std::string::npos || closePos <= openPos) {
        return false;
    }

    std::string keyword = TextUtil::toLowerCase(TextUtil::trim(token.substr(0, openPos)));
    std::string content = token.substr(openPos + 1, closePos - openPos - 1);
    parseAngleBracket(content, amount, cardType);

    // Map keyword to CostPartType
    if (keyword == "sac" || keyword == "sacrifice") {
        costType = CostPartType::Sacrifice;
    } else if (keyword == "exile") {
        costType = CostPartType::Exile;
    } else if (keyword == "discard") {
        costType = CostPartType::Discard;
    } else if (keyword == "paylife" || keyword == "pay") {
        costType = CostPartType::PayLife;
    } else if (keyword == "tapxtype" || keyword == "taptype") {
        costType = CostPartType::Tap;
    } else if (keyword == "untapxtype") {
        costType = CostPartType::Untap;
    } else if (keyword == "addcounter") {
        costType = CostPartType::Damage; // placeholder, not fully supported yet
    } else if (keyword == "removecounter") {
        costType = CostPartType::RemoveCounter;
    } else if (keyword == "reveal") {
        costType = CostPartType::Reveal;
    } else if (keyword == "draw") {
        costType = CostPartType::Draw;
    } else if (keyword == "return") {
        costType = CostPartType::Return;
    } else if (keyword == "gainlife") {
        costType = CostPartType::GainLife;
    } else {
        return false; // Unknown cost type
    }
    return true;
}

} // anonymous namespace

Cost buildCost(const std::string& costStr) {
    Cost cost;

    if (costStr.empty()) return cost;

    // Split cost string by spaces
    auto tokens = TextUtil::split(costStr, ' ');
    std::string manaPart; // accumulate mana symbols

    for (const auto& token : tokens) {
        std::string t = TextUtil::trim(token);
        if (t.empty()) continue;

        std::string lower = TextUtil::toLowerCase(t);

        // Tap cost
        if (lower == "t" || lower == "tap") {
            cost.setTapCost(true);
            continue;
        }

        // Untap cost
        if (lower == "q" || lower == "untap") {
            // Cost doesn't have explicit untap, but we can track it
            continue;
        }

        // X mana marker
        if (lower == "x" || lower == "xmin") {
            cost.setHasX(true);
            continue;
        }

        // Angle bracket costs: Sac<1/Creature>, PayLife<3>, etc.
        CostPartType partType;
        std::string partAmount, partCardType;
        if (parseAngleCost(t, partType, partAmount, partCardType)) {
            CostPart part;
            part.type = partType;
            part.amount = partAmount;
            part.cardType = partCardType;
            cost.addCostPart(part);
            continue;
        }

        // Otherwise it's part of the mana cost
        if (!manaPart.empty()) manaPart += " ";
        manaPart += t;
    }

    // Parse accumulated mana symbols
    if (!manaPart.empty()) {
        auto mc = ManaCost::parse(manaPart);
        cost.setManaCost(mc);
    }

    return cost;
}

} // namespace CostFactory
} // namespace forge
