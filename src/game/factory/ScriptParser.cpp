#include "game/factory/ScriptParser.h"
#include "util/FileSection.h"
#include "util/TextUtil.h"

namespace forge {

namespace ScriptParser {

std::unordered_map<std::string, std::string> parse(const std::string& input) {
    // FileSection::parseToMap handles "Key$ Value | Key$ Value" format
    auto raw = FileSection::parseToMap(input, '$');

    // Normalize keys to lowercase for case-insensitive lookup
    std::unordered_map<std::string, std::string> result;
    for (const auto& [k, v] : raw) {
        result[TextUtil::toLowerCase(k)] = TextUtil::trim(v);
    }
    return result;
}

std::string get(const std::unordered_map<std::string, std::string>& params,
                const std::string& key, const std::string& defaultValue) {
    auto it = params.find(TextUtil::toLowerCase(key));
    return (it != params.end()) ? it->second : defaultValue;
}

int getInt(const std::unordered_map<std::string, std::string>& params,
           const std::string& key, int defaultValue) {
    auto it = params.find(TextUtil::toLowerCase(key));
    if (it == params.end()) return defaultValue;
    return TextUtil::parseInt(it->second, defaultValue);
}

bool hasKey(const std::unordered_map<std::string, std::string>& params,
            const std::string& key) {
    return params.count(TextUtil::toLowerCase(key)) > 0;
}

} // namespace ScriptParser
} // namespace forge
