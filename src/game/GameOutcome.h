#pragma once

#include "game/GameEnums.h"
#include "game/Player.h"

#include <map>
#include <string>
#include <vector>

namespace forge {

// Forward declarations
class Player;

// Player outcome for a single game
struct PlayerOutcome {
    bool hasWon = false;
    GameLossReason lossReason = GameLossReason::Conceded;
    std::string altWinSource;

    static PlayerOutcome win() {
        PlayerOutcome o;
        o.hasWon = true;
        return o;
    }

    static PlayerOutcome loss(GameLossReason reason) {
        PlayerOutcome o;
        o.hasWon = false;
        o.lossReason = reason;
        return o;
    }

    static PlayerOutcome altWin(const std::string& source) {
        PlayerOutcome o;
        o.hasWon = true;
        o.altWinSource = source;
        return o;
    }

    static PlayerOutcome draw() {
        PlayerOutcome o;
        o.hasWon = false;
        o.lossReason = GameLossReason::IntentionalDraw;
        return o;
    }
};

// Game outcome: records the result of a completed game
// Maps to forge.game.GameOutcome
class GameOutcome {
public:
    GameOutcome() = default;

    void setWinCondition(GameEndReason reason) { winCondition_ = reason; }
    GameEndReason getWinCondition() const { return winCondition_; }

    void setLastTurnNumber(int turn) { lastTurnNumber_ = turn; }
    int getLastTurnNumber() const { return lastTurnNumber_; }

    bool isDraw() const { return winCondition_ == GameEndReason::Draw; }

    // Player outcomes
    void setPlayerOutcome(int playerId, const PlayerOutcome& outcome) {
        playerOutcomes_[playerId] = outcome;
    }

    const PlayerOutcome* getPlayerOutcome(int playerId) const {
        auto it = playerOutcomes_.find(playerId);
        return (it != playerOutcomes_.end()) ? &it->second : nullptr;
    }

    int getWinningTeam() const { return winningTeam_; }
    void setWinningTeam(int team) { winningTeam_ = team; }

    std::string toString() const;

private:
    GameEndReason winCondition_ = GameEndReason::AllOpponentsLost;
    int lastTurnNumber_ = 0;
    int winningTeam_ = -1;
    std::map<int, PlayerOutcome> playerOutcomes_;
};

} // namespace forge
