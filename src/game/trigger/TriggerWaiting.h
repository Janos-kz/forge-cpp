#pragma once

#include "game/trigger/TriggerType.h"
#include "game/ability/AbilityKey.h"

#include <map>
#include <memory>

namespace forge {

class Trigger;
class Player;

// TriggerWaiting: a deferred trigger event that waits for stack to unfreeze
// Maps to forge.game.trigger.TriggerWaiting
struct TriggerWaiting {
    TriggerType mode;
    RunParams params;
};

} // namespace forge
