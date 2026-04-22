#pragma once

#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>

namespace forge {

class TextUtil {
public:
    // String splitting with delimiter
    static std::vector<std::string> split(const std::string& s, char delim);
    static std::vector<std::string> split(const std::string& s, const std::string& delim);
    static std::vector<std::string> splitWithParen(const std::string& s, char delim);

    // Join
    static std::string join(const std::vector<std::string>& parts, const std::string& delim);

    // Trimming
    static std::string trim(const std::string& s);
    static std::string trimLeft(const std::string& s);
    static std::string trimRight(const std::string& s);

    // Case
    static std::string toLowerCase(const std::string& s);
    static std::string toUpperCase(const std::string& s);
    static bool equalsIgnoreCase(const std::string& a, const std::string& b);
    static bool startsWithIgnoreCase(const std::string& s, const std::string& prefix);
    static bool endsWithIgnoreCase(const std::string& s, const std::string& suffix);

    // Replace
    static std::string replace(const std::string& s, const std::string& from, const std::string& to);
    static std::string replaceAll(const std::string& s, const std::string& from, const std::string& to);

    // Fast string replace (for card names with no regex needed)
    static void fastReplace(std::string& str, const std::string& from, const std::string& to);

    // Parse int/float
    static int parseInt(const std::string& s, int defaultValue = 0);
    static int parseIntWithDefault(const std::string& s, int defaultValue);
    static bool tryParseInt(const std::string& s, int& result);

    // Contains
    static bool contains(const std::string& s, const std::string& sub);
    static bool containsIgnoreCase(const std::string& s, const std::string& sub);

    // Capitalize
    static std::string capitalize(const std::string& s);

    // Extract value between delimiters
    static std::string extractBetween(const std::string& s, const std::string& open, const std::string& close);

    // Safe substring
    static std::string safeSubstring(const std::string& s, size_t start, size_t len = std::string::npos);

    // Is empty or whitespace
    static bool isBlank(const std::string& s);

    // Split key-value pair (first occurrence of delimiter)
    static bool splitKeyValue(const std::string& s, char delim, std::string& key, std::string& value);
};

} // namespace forge
