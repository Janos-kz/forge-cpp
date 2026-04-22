#include "game/spellability/Cost.h"
#include "game/Player.h"
#include "game/Card.h"
#include "game/spellability/SpellAbility.h"
#include "game/ManaPool.h"

namespace forge {

std::string Cost::toString() const {
    std::string result;
    if (tapCost_) result += "{T} ";
    if (hasMana_) result += manaCost_.toString() + " ";
    for (const auto& part : costParts_) {
        result += costPartTypeToString(part.type);
        if (!part.amount.empty()) result += "(" + part.amount + ")";
        if (!part.cardType.empty()) result += "<" + part.cardType + ">";
        result += " ";
    }
    if (xPaid_ > 0) result += "[X=" + std::to_string(xPaid_) + "] ";
    if (paidLife_ > 0) result += "[Life=" + std::to_string(paidLife_) + "] ";
    return result;
}

bool Cost::canPay(Player* player, SpellAbility* sa) const {
    if (!player) return false;

    // Check mana cost
    if (hasMana_) {
        if (!player->getManaPool().canPay(manaCost_)) {
            return false;
        }
    }

    // Check tap cost
    if (tapCost_) {
        Card* host = sa ? sa->getHostCard() : nullptr;
        if (!host || host->isTapped()) {
            return false;
        }
    }

    // Check other cost parts
    for (const auto& part : costParts_) {
        switch (part.type) {
            case CostPartType::PayLife: {
                int amount = 0;
                try { amount = std::stoi(part.amount); } catch (...) { amount = 1; }
                if (!player->canPayLife(amount)) return false;
                break;
            }
            case CostPartType::Tap: {
                Card* host = sa ? sa->getHostCard() : nullptr;
                if (!host || host->isTapped()) return false;
                break;
            }
            case CostPartType::Sacrifice:
            case CostPartType::Exile:
            case CostPartType::Discard:
            case CostPartType::Mill:
            case CostPartType::Draw:
                // These require valid targets — for now, always pass canPay
                // Full validation happens during payment
                break;
            default:
                break;
        }
    }

    return true;
}

void Cost::pay(Player* player, SpellAbility* sa) {
    if (!player) return;

    // Pay mana cost
    if (hasMana_) {
        player->getManaPool().payCost(manaCost_);
    }

    // Pay tap cost
    if (tapCost_) {
        Card* host = sa ? sa->getHostCard() : nullptr;
        if (host) host->setTapped(true);
    }

    // Pay other cost parts
    for (const auto& part : costParts_) {
        int amount = 0;
        try { amount = std::stoi(part.amount); } catch (...) { amount = 1; }

        switch (part.type) {
            case CostPartType::PayLife:
                player->payLife(amount);
                paidLife_ += amount;
                break;
            case CostPartType::Tap: {
                Card* host = sa ? sa->getHostCard() : nullptr;
                if (host) host->setTapped(true);
                break;
            }
            case CostPartType::GainLife:
                player->gainLife(amount);
                break;
            case CostPartType::Sacrifice:
            case CostPartType::Exile:
            case CostPartType::Discard:
            case CostPartType::Mill:
            case CostPartType::Draw:
                // These require player interaction — handled externally
                break;
            default:
                break;
        }
    }
}

} // namespace forge
