#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <fstream>

namespace forge {

// FileSection: INI-like key-value parser
// Used extensively for parsing card scripts and config files
// Format:
//   [SectionName]
//   Key1=Value1
//   Key2=Value2
//
// Also supports header-less key-value files (like card scripts):
//   Name:CardName
//   ManaCost:2W
//   Types:Creature Bear
class FileSection {
public:
    // Parse a map from a string with key-value pairs separated by $ char
    // e.g., "SP$ Draw | NumCards$ 3" -> {"SP":"Draw", "NumCards":"3"}
    // '|' is treated as sub-separator for the value
    static std::unordered_map<std::string, std::string> parseToMap(
        const std::string& input, char kvSeparator = '$');

    // Parse a file into sections
    static std::unordered_map<std::string, FileSection> parseFile(const std::string& filename);

    // Parse a string into sections
    static std::unordered_map<std::string, FileSection> parseString(const std::string& content);

    // Parse a flat file (no sections) into key-value pairs
    static std::unordered_map<std::string, std::string> parseFlatFile(const std::string& filename);

    FileSection() = default;
    explicit FileSection(const std::string& name) : name_(name) {}

    // Get a value by key
    std::string get(const std::string& key) const;
    std::string get(const std::string& key, const std::string& defaultValue) const;
    int getInt(const std::string& key, int defaultValue = 0) const;
    bool getBool(const std::string& key, bool defaultValue = false) const;

    // Set a value
    void put(const std::string& key, const std::string& value);

    // Check if key exists
    bool has(const std::string& key) const;

    // Get all keys
    std::vector<std::string> getKeys() const;

    // Get section name
    const std::string& getName() const { return name_; }

    // Get all entries as a map
    const std::unordered_map<std::string, std::string>& getAll() const { return entries_; }

private:
    std::string name_;
    std::unordered_map<std::string, std::string> entries_;

    void parseLines(const std::vector<std::string>& lines);
};

} // namespace forge
