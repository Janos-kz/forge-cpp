#pragma once

#include <map>
#include <memory>
#include <string>

namespace forge {

class Card;
class ReplacementEffect;

// ReplacementFactory: parse replacement effect strings
namespace ReplacementFactory {

std::unique_ptr<ReplacementEffect> buildReplacement(
    const std::string& rawStr,
    Card* card,
    const std::map<std::string, std::string, std::less<>>& svars);

} // namespace ReplacementFactory
} // namespace forge
