#include "game/GameOutcome.h"
#include "game/GameEnums.h"

namespace forge {

std::string GameOutcome::toString() const {
    std::string result = "GameOutcome: " + gameEndReasonToString(winCondition_);
    result += " (turn " + std::to_string(lastTurnNumber_) + ")";
    if (winningTeam_ >= 0) {
        result += " winningTeam=" + std::to_string(winningTeam_);
    }
    for (const auto& [id, outcome] : playerOutcomes_) {
        result += "\n  Player " + std::to_string(id) + ": ";
        if (outcome.hasWon) {
            result += "WON";
            if (!outcome.altWinSource.empty()) {
                result += " (" + outcome.altWinSource + ")";
            }
        } else {
            result += "LOST";
        }
    }
    return result;
}

} // namespace forge
