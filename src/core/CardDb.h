#pragma once

#include "core/PaperCard.h"
#include "core/CardRules.h"
#include "core/MagicColor.h"
#include "core/ManaCost.h"
#include "core/CardEnums.h"

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <functional>

namespace forge {

// CardDb: the card database holding all PaperCard instances
// Supports lookup by name, edition, art preference
class CardDb {
public:
    CardDb() = default;

    // Add a card to the database
    void addCard(const PaperCard& card);

    // Add cards from a CardRules (creates a PaperCard for it)
    PaperCard addCardFromRules(std::shared_ptr<CardRules> rules, const std::string& edition = "",
                               const std::string& collectorNumber = "", int artIndex = 0);

    // ========== Lookup methods ==========

    // Get all cards with a given name (across all editions/printings)
    std::vector<PaperCard> getCardsByName(const std::string& name) const;

    // Get the "best" (preferred) card by name
    const PaperCard* getCard(const std::string& name) const;
    PaperCard* getCardMutable(const std::string& name);

    // Get a specific printing
    const PaperCard* getCard(const std::string& name, const std::string& edition,
                             int artIndex = 0) const;
    const PaperCard* getCard(const std::string& name, const std::string& edition,
                             const std::string& collectorNumber) const;

    // Get CardRules by face name
    const CardRules* getCardRules(const std::string& name) const;
    std::shared_ptr<CardRules> getCardRulesShared(const std::string& name) const;

    // Get all unique card names
    std::vector<std::string> getAllCardNames() const;

    // Get all cards
    const std::vector<PaperCard>& getAllCards() const { return allCards_; }

    // Get total card count
    size_t size() const { return uniqueCards_.size(); }

    // Get total printings count (including duplicates)
    size_t totalPrintings() const { return allCards_.size(); }

    // Predicates / Queries
    std::vector<PaperCard> findCards(std::function<bool(const PaperCard&)> predicate) const;
    std::vector<PaperCard> findByColor(const ColorSet& color) const;
    std::vector<PaperCard> findByType(CoreType type) const;
    std::vector<PaperCard> findByCmc(int cmc) const;
    std::vector<PaperCard> findByRarity(CardRarity rarity) const;
    std::vector<PaperCard> findBySet(const std::string& setCode) const;

    // Art preference
    PaperCard::ArtPreference getArtPreference() const { return artPreference_; }
    void setArtPreference(PaperCard::ArtPreference pref) { artPreference_ = pref; }

    // Set code to alias mapping
    void addSetAlias(const std::string& alias, const std::string& realSetCode);
    std::string resolveSetAlias(const std::string& code) const;

    // ========== Loading ==========

    // Load card scripts from a directory
    // Expected structure: cardsfolder/a/..., cardsfolder/b/..., etc.
    int loadCardsFromFolder(const std::string& folderPath);
    int loadCardFromFile(const std::string& filePath);
    int loadCardsFromArchive(const std::string& archivePath); // For cardsfolder.zip

private:
    // Storage
    std::vector<PaperCard> allCards_; // All printings (with duplicates)
    std::unordered_map<std::string, PaperCard> uniqueCards_; // name -> best printing
    std::unordered_map<std::string, std::shared_ptr<CardRules>> rulesByName_; // name -> CardRules
    std::unordered_map<std::string, std::vector<PaperCard>> cardsByName_; // name -> all printings

    // Edition info (set code -> card names in that set)
    std::unordered_map<std::string, std::vector<std::string>> cardsBySet_;

    // Art tracking
    std::unordered_map<std::string, int> artIds_; // name+set -> next art index
    PaperCard::ArtPreference artPreference_ = PaperCard::ArtPreference::LatestArtAllSets;

    // Set aliases
    std::unordered_map<std::string, std::string> setAliases_;

    // Internal
    void chooseBestPrinting(const std::string& name);
};

} // namespace forge
