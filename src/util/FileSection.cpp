#include "util/FileSection.h"
#include "util/TextUtil.h"
#include <algorithm>

namespace forge {

std::unordered_map<std::string, std::string> FileSection::parseToMap(
        const std::string& input, char kvSeparator) {
    std::unordered_map<std::string, std::string> result;

    auto parts = TextUtil::split(input, '|');
    for (auto& part : parts) {
        part = TextUtil::trim(part);
        if (part.empty()) continue;

        size_t sepPos = part.find(kvSeparator);
        if (sepPos == std::string::npos) continue;

        std::string key = TextUtil::trim(part.substr(0, sepPos));
        std::string value = TextUtil::trim(part.substr(sepPos + 1));

        if (!key.empty()) {
            result[key] = value;
        }
    }

    return result;
}

std::unordered_map<std::string, FileSection> FileSection::parseFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return {};
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }

    return parseString(TextUtil::join(lines, "\n"));
}

std::unordered_map<std::string, FileSection> FileSection::parseString(const std::string& content) {
    std::unordered_map<std::string, FileSection> sections;
    FileSection* current = nullptr;

    std::istringstream stream(content);
    std::string line;

    while (std::getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        line = TextUtil::trim(line);

        if (line.empty() || line[0] == '#' || line[0] == ';') continue;

        if (line[0] == '[' && line.back() == ']') {
            std::string sectionName = line.substr(1, line.size() - 2);
            TextUtil::trim(sectionName);
            current = &sections[sectionName];
            continue;
        }

        if (!current) {
            current = &sections[""];
        }

        std::string key, value;
        if (TextUtil::splitKeyValue(line, ':', key, value)) {
            if (!key.empty()) {
                current->put(key, value);
            }
        }
    }

    return sections;
}

std::unordered_map<std::string, std::string> FileSection::parseFlatFile(const std::string& filename) {
    auto sections = parseFile(filename);
    if (sections.empty()) return {};

    if (sections.count("") > 0) {
        return sections[""].getAll();
    }
    return sections.begin()->second.getAll();
}

std::string FileSection::get(const std::string& key) const {
    auto it = entries_.find(key);
    return (it != entries_.end()) ? it->second : "";
}

std::string FileSection::get(const std::string& key, const std::string& defaultValue) const {
    auto it = entries_.find(key);
    return (it != entries_.end()) ? it->second : defaultValue;
}

int FileSection::getInt(const std::string& key, int defaultValue) const {
    auto it = entries_.find(key);
    if (it == entries_.end()) return defaultValue;
    return TextUtil::parseInt(it->second, defaultValue);
}

bool FileSection::getBool(const std::string& key, bool defaultValue) const {
    auto it = entries_.find(key);
    if (it == entries_.end()) return defaultValue;
    std::string val = TextUtil::toLowerCase(it->second);
    if (val == "true" || val == "yes" || val == "1") return true;
    if (val == "false" || val == "no" || val == "0") return false;
    return defaultValue;
}

void FileSection::put(const std::string& key, const std::string& value) {
    entries_[key] = value;
}

bool FileSection::has(const std::string& key) const {
    return entries_.count(key) > 0;
}

std::vector<std::string> FileSection::getKeys() const {
    std::vector<std::string> keys;
    for (const auto& [k, v] : entries_) {
        keys.push_back(k);
    }
    return keys;
}

} // namespace forge
