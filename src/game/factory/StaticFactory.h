#pragma once

#include <map>
#include <memory>
#include <string>

namespace forge {

class Card;
class StaticAbility;

// StaticFactory: parse static ability strings
namespace StaticFactory {

std::unique_ptr<StaticAbility> buildStaticAbility(
    const std::string& rawStr,
    Card* card,
    const std::map<std::string, std::string, std::less<>>& svars);

} // namespace StaticFactory
} // namespace forge
