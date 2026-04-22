#pragma once

#include <string>
#include <unordered_map>

namespace forge {

// ScriptParser: parse Forge card script strings into key-value maps
// Format: "Key$ Value | Key$ Value | ..."
// Used by AbilityFactory, TriggerFactory, ReplacementFactory, StaticFactory
namespace ScriptParser {

// Parse a pipe-and-dollar script string into a map with lowercase keys
// e.g., "SP$ DealDamage | ValidTgts$ Any | NumDmg$ 3"
//   → {"sp":"DealDamage", "validtgts":"Any", "numdmg":"3"}
std::unordered_map<std::string, std::string> parse(const std::string& input);

// Get a value from a parsed map, with optional default (case-insensitive key)
std::string get(const std::unordered_map<std::string, std::string>& params,
                const std::string& key, const std::string& defaultValue = "");

int getInt(const std::unordered_map<std::string, std::string>& params,
           const std::string& key, int defaultValue = 0);

bool hasKey(const std::unordered_map<std::string, std::string>& params,
            const std::string& key);

} // namespace ScriptParser
} // namespace forge
