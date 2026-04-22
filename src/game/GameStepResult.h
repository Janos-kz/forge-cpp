#pragma once

#include <string>

namespace forge {

// Result of a single game loop step
// Used by PhaseHandler::mainLoopStep() to communicate what happened
enum class GameStepResult {
    Continue,          // step completed, more steps to do
    PhaseChange,       // phase changed, UI should update display
    WaitingForInput,   // waiting for player controller to respond
    GameOver           // game has ended
};

inline const char* gameStepResultToString(GameStepResult r) {
    switch (r) {
        case GameStepResult::Continue: return "Continue";
        case GameStepResult::PhaseChange: return "PhaseChange";
        case GameStepResult::WaitingForInput: return "WaitingForInput";
        case GameStepResult::GameOver: return "GameOver";
        default: return "Unknown";
    }
}

} // namespace forge
