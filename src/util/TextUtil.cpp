#include "util/TextUtil.h"

namespace forge {

std::vector<std::string> TextUtil::split(const std::string& s, char delim) {
    std::vector<std::string> result;
    std::istringstream stream(s);
    std::string token;
    while (std::getline(stream, token, delim)) {
        result.push_back(token);
    }
    return result;
}

std::vector<std::string> TextUtil::split(const std::string& s, const std::string& delim) {
    std::vector<std::string> result;
    if (delim.empty()) {
        result.push_back(s);
        return result;
    }
    size_t start = 0;
    size_t pos = s.find(delim, start);
    while (pos != std::string::npos) {
        result.push_back(s.substr(start, pos - start));
        start = pos + delim.length();
        pos = s.find(delim, start);
    }
    result.push_back(s.substr(start));
    return result;
}

std::vector<std::string> TextUtil::splitWithParen(const std::string& s, char delim) {
    std::vector<std::string> result;
    int parenDepth = 0;
    std::string current;

    for (char c : s) {
        if (c == '(') parenDepth++;
        else if (c == ')') parenDepth--;

        if (c == delim && parenDepth == 0) {
            result.push_back(current);
            current.clear();
        } else {
            current += c;
        }
    }
    if (!current.empty()) {
        result.push_back(current);
    }
    return result;
}

std::string TextUtil::join(const std::vector<std::string>& parts, const std::string& delim) {
    std::string result;
    for (size_t i = 0; i < parts.size(); i++) {
        if (i > 0) result += delim;
        result += parts[i];
    }
    return result;
}

std::string TextUtil::trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\n\r\f\v");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\n\r\f\v");
    return s.substr(start, end - start + 1);
}

std::string TextUtil::trimLeft(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\n\r\f\v");
    return (start == std::string::npos) ? "" : s.substr(start);
}

std::string TextUtil::trimRight(const std::string& s) {
    size_t end = s.find_last_not_of(" \t\n\r\f\v");
    return (end == std::string::npos) ? "" : s.substr(0, end + 1);
}

std::string TextUtil::toLowerCase(const std::string& s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}

std::string TextUtil::toUpperCase(const std::string& s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return result;
}

bool TextUtil::equalsIgnoreCase(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    return std::equal(a.begin(), a.end(), b.begin(),
        [](char ca, char cb) { return std::tolower(ca) == std::tolower(cb); });
}

bool TextUtil::startsWithIgnoreCase(const std::string& s, const std::string& prefix) {
    if (s.size() < prefix.size()) return false;
    return std::equal(prefix.begin(), prefix.end(), s.begin(),
        [](char ca, char cb) { return std::tolower(ca) == std::tolower(cb); });
}

bool TextUtil::endsWithIgnoreCase(const std::string& s, const std::string& suffix) {
    if (s.size() < suffix.size()) return false;
    return std::equal(suffix.rbegin(), suffix.rend(), s.rbegin(),
        [](char ca, char cb) { return std::tolower(ca) == std::tolower(cb); });
}

std::string TextUtil::replace(const std::string& s, const std::string& from, const std::string& to) {
    size_t pos = s.find(from);
    if (pos == std::string::npos) return s;
    std::string result = s;
    result.replace(pos, from.length(), to);
    return result;
}

std::string TextUtil::replaceAll(const std::string& s, const std::string& from, const std::string& to) {
    if (from.empty()) return s;
    std::string result;
    size_t lastPos = 0;
    size_t pos = s.find(from, lastPos);
    while (pos != std::string::npos) {
        result += s.substr(lastPos, pos - lastPos);
        result += to;
        lastPos = pos + from.length();
        pos = s.find(from, lastPos);
    }
    result += s.substr(lastPos);
    return result;
}

void TextUtil::fastReplace(std::string& str, const std::string& from, const std::string& to) {
    if (from.empty()) return;
    size_t pos = 0;
    while ((pos = str.find(from, pos)) != std::string::npos) {
        str.replace(pos, from.length(), to);
        pos += to.length();
    }
}

int TextUtil::parseInt(const std::string& s, int defaultValue) {
    try {
        return std::stoi(trim(s));
    } catch (...) {
        return defaultValue;
    }
}

int TextUtil::parseIntWithDefault(const std::string& s, int defaultValue) {
    return parseInt(s, defaultValue);
}

bool TextUtil::tryParseInt(const std::string& s, int& result) {
    try {
        size_t pos;
        result = std::stoi(trim(s), &pos);
        return pos == s.size();
    } catch (...) {
        return false;
    }
}

bool TextUtil::contains(const std::string& s, const std::string& sub) {
    return s.find(sub) != std::string::npos;
}

bool TextUtil::containsIgnoreCase(const std::string& s, const std::string& sub) {
    return toLowerCase(s).find(toLowerCase(sub)) != std::string::npos;
}

std::string TextUtil::capitalize(const std::string& s) {
    if (s.empty()) return s;
    std::string result = s;
    result[0] = std::toupper(result[0]);
    return result;
}

std::string TextUtil::extractBetween(const std::string& s, const std::string& open, const std::string& close) {
    size_t start = s.find(open);
    if (start == std::string::npos) return "";
    start += open.length();
    size_t end = s.find(close, start);
    if (end == std::string::npos) return s.substr(start);
    return s.substr(start, end - start);
}

std::string TextUtil::safeSubstring(const std::string& s, size_t start, size_t len) {
    if (start >= s.size()) return "";
    return s.substr(start, len);
}

bool TextUtil::isBlank(const std::string& s) {
    return s.find_first_not_of(" \t\n\r\f\v") == std::string::npos;
}

bool TextUtil::splitKeyValue(const std::string& s, char delim, std::string& key, std::string& value) {
    size_t pos = s.find(delim);
    if (pos == std::string::npos) {
        key = trim(s);
        value = "";
        return false;
    }
    key = trim(s.substr(0, pos));
    value = trim(s.substr(pos + 1));
    return true;
}

} // namespace forge
