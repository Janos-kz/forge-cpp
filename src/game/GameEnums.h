#pragma once

#include <string>

namespace forge {

// Game end reasons
// Maps to forge.game.GameEndReason
enum class GameEndReason {
    AllOpponentsLost,
    Draw,
    WinsGameSpellEffect,
    AllHumansLost,
    AllOpposingTeamsLost
};

// Game stages
// Maps to forge.game.GameStage
enum class GameStage {
    BeforeMulligan = 0,
    Mulligan,
    Play,
    RestartedByKarn,
    GameOver
};

inline std::string gameEndReasonToString(GameEndReason r) {
    switch (r) {
        case GameEndReason::AllOpponentsLost: return "AllOpponentsLost";
        case GameEndReason::Draw: return "Draw";
        case GameEndReason::WinsGameSpellEffect: return "WinsGameSpellEffect";
        case GameEndReason::AllHumansLost: return "AllHumansLost";
        case GameEndReason::AllOpposingTeamsLost: return "AllOpposingTeamsLost";
        default: return "Unknown";
    }
}

} // namespace forge
