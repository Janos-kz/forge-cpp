#pragma once

#include "game/spellability/Cost.h"

#include <string>

namespace forge {

// CostFactory: parse Forge cost strings into Cost objects
// Format: "2R T Sac<1/Creature> PayLife<3> X"
namespace CostFactory {

// Build a Cost from a cost string
Cost buildCost(const std::string& costStr);

} // namespace CostFactory
} // namespace forge
