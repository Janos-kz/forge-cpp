#pragma once

#include <map>
#include <memory>
#include <string>

namespace forge {

class Card;
class Trigger;

// TriggerFactory: parse trigger strings into Trigger subclass instances
// Format: "Mode$ ChangesZone | Origin$ Any | Destination$ Battlefield | Execute$ TrigEffect"
namespace TriggerFactory {

// Build a Trigger from a raw trigger string
std::unique_ptr<Trigger> buildTrigger(
    const std::string& rawStr,
    Card* card,
    const std::map<std::string, std::string, std::less<>>& svars);

} // namespace TriggerFactory
} // namespace forge
