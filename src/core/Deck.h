#pragma once

#include "core/PaperCard.h"
#include "core/CardEnums.h"
#include "core/CardType.h"

#include <string>
#include <vector>
#include <unordered_map>
#include <functional>

namespace forge {

// DeckSection: the different sections of a deck
enum class DeckSection {
    Main,         // Main deck
    Sideboard,    // Sideboard
    Commander,    // Commander
    Avatar,       // Vanguard avatar
    Planes,       // Plane deck (Planechase)
    Schemes,      // Scheme deck (Archenemy)
    Conspiracy,   // Conspiracy deck
    Dungeon,      // Dungeon deck
    Attractions,  // Attraction deck
    Contraptions, // Contraption deck
    Extra,        // Extra cards

    Count
};

inline const char* deckSectionToString(DeckSection s) {
    switch (s) {
        case DeckSection::Main:         return "Main";
        case DeckSection::Sideboard:    return "Sideboard";
        case DeckSection::Commander:    return "Commander";
        case DeckSection::Avatar:       return "Avatar";
        case DeckSection::Planes:       return "Planes";
        case DeckSection::Schemes:      return "Schemes";
        case DeckSection::Conspiracy:   return "Conspiracy";
        case DeckSection::Dungeon:      return "Dungeon";
        case DeckSection::Attractions:  return "Attractions";
        case DeckSection::Contraptions: return "Contraptions";
        case DeckSection::Extra:        return "Extra";
        default:                        return "Unknown";
    }
}

// CardPool: a named collection of cards with quantities
class CardPool {
public:
    // Add cards
    void add(const PaperCard& card, int count = 1);
    void add(const std::string& cardName, int count = 1);

    // Remove cards
    void remove(const std::string& cardName, int count = 1);
    void removeAll(const std::string& cardName);
    void clear();

    // Query
    int count(const std::string& cardName) const;
    int countAll() const;
    bool contains(const std::string& cardName) const;
    bool isEmpty() const { return pool_.empty(); }

    // Get all entries
    const std::unordered_map<std::string, int>& getAll() const { return pool_; }
    std::vector<std::string> getCardNames() const;

    // Iterate
    std::vector<std::pair<std::string, int>> getEntries() const;

    // Average CMC (using CardDb for lookup)
    // double getAverageCmc(const CardDb& db) const;

private:
    std::unordered_map<std::string, int> pool_; // card name -> quantity
};

// DeckFormat: defines the rules for different deck formats
enum class DeckFormat {
    Constructed,      // Standard 60-card + 15 sideboard
    Commander,        // 100-card singleton, 1 commander
    Oathbreaker,      // 60-card + 1 planeswalker + 1 signature spell
    Brawl,            // 60-card singleton, commander from standard
    TinyLeaders,      // 50-card singleton, commander with CMC <= 3
    Pauper,           // 60-card, commons only
    Pioneer,          // Constructed with Pioneer-legal cards
    Modern,           // Constructed with Modern-legal cards
    Standard,         // Constructed with Standard-legal cards
    Legacy,           // Constructed with Legacy-legal cards
    Vintage,          // Constructed with almost all cards
    Limited,          // Draft or sealed pool
    QuestDeck,        // Quest mode deck
    Adventure,        // Adventure mode
    Vanguard,         // Vanguard format
    Planechase,       // Planechase format
    Archenemy,        // Archenemy format
    Puzzle,           // Puzzle mode
    MomirBasic,       // Momir Basic variant

    Count
};

// Deck: the main deck class with organized sections
class Deck {
public:
    Deck() = default;
    explicit Deck(const std::string& name) : name_(name) {}

    // Name
    const std::string& getName() const { return name_; }
    void setName(const std::string& name) { name_ = name; }

    // Comment
    const std::string& getComment() const { return comment_; }
    void setComment(const std::string& c) { comment_ = c; }

    // Tags
    void addTag(const std::string& tag) { tags_.push_back(tag); }
    const std::vector<std::string>& getTags() const { return tags_; }

    // Section access
    CardPool& getSection(DeckSection section) { return sections_[static_cast<int>(section)]; }
    const CardPool& getSection(DeckSection section) const { return sections_[static_cast<int>(section)]; }

    // Convenience accessors
    CardPool& getMain() { return getSection(DeckSection::Main); }
    const CardPool& getMain() const { return getSection(DeckSection::Main); }
    CardPool& getSideboard() { return getSection(DeckSection::Sideboard); }
    const CardPool& getSideboard() const { return getSection(DeckSection::Sideboard); }
    CardPool& getCommander() { return getSection(DeckSection::Commander); }
    const CardPool& getCommander() const { return getSection(DeckSection::Commander); }

    // Counts
    int getMainCount() const { return getSection(DeckSection::Main).countAll(); }
    int getSideboardCount() const { return getSection(DeckSection::Sideboard).countAll(); }
    int getTotalCount() const;

    // Commander access
    std::string getCommanderName() const;
    bool hasCommander() const { return getSection(DeckSection::Commander).countAll() > 0; }

    // Average CMC of main deck
    // double getAverageCmc(const CardDb& db) const;

    // Format validation
    std::string getConformanceProblem(DeckFormat format) const;
    bool isLegal(DeckFormat format) const { return getConformanceProblem(format).empty(); }

    // Serialization
    std::string toString() const;
    static Deck fromString(const std::string& content);

    // Comparison
    bool operator==(const Deck& o) const;
    bool operator!=(const Deck& o) const { return !(*this == o); }

private:
    std::string name_;
    std::string comment_;
    std::vector<std::string> tags_;
    CardPool sections_[static_cast<int>(DeckSection::Count)];
};

} // namespace forge
