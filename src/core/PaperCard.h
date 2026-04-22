#pragma once

#include "core/CardRules.h"
#include "core/CardEnums.h"
#include <string>
#include <memory>
#include <functional>

namespace forge {

// PaperCard: a specific printing of a card
// References CardRules for game data, but stores edition/print info separately
class PaperCard {
public:
    // Card art preference (for choosing which printing to display)
    enum class ArtPreference {
        LatestArtAllSets,     // Latest printing across all sets
        OriginalArtAllSets,   // Original printing across all sets
        LatestArtCoreExpansions, // Latest in core + expansion only
        OriginalArtCoreExpansions // Original in core + expansion only
    };

    PaperCard() = default;
    PaperCard(std::shared_ptr<CardRules> rules, const std::string& edition,
              const std::string& collectorNumber, int artIndex = 0);

    // Identity
    const std::string& getName() const { return name_; }
    std::string getDisplayName() const;

    // Edition (set code)
    const std::string& getEdition() const { return edition_; }
    void setEdition(const std::string& e) { edition_ = e; }

    // Collector number
    const std::string& getCollectorNumber() const { return collectorNumber_; }
    void setCollectorNumber(const std::string& cn) { collectorNumber_ = cn; }

    // Artist
    const std::string& getArtist() const { return artist_; }
    void setArtist(const std::string& a) { artist_ = a; }

    // Art index (for cards with multiple arts)
    int getArtIndex() const { return artIndex_; }
    void setArtIndex(int i) { artIndex_ = i; }

    // Foil
    bool isFoil() const { return foil_; }
    PaperCard getFoilVersion() const;
    PaperCard getNonFoilVersion() const;

    // Rules access
    std::shared_ptr<CardRules> getRules() const { return rules_; }
    const CardFace& getMainFace() const;

    // Rarity
    CardRarity getRarity() const { return rules_ ? rules_->getRarity() : CardRarity::Unknown; }

    // Comparison
    bool operator<(const PaperCard& o) const;
    bool operator==(const PaperCard& o) const;

    // Image key
    std::string getImageKey(bool altState = false) const;

    // Sortable name for display (name + edition + collector number)
    std::string getSortableName() const;

    // Validity
    bool isValid() const { return rules_ != nullptr && !name_.empty(); }

    // Functional variant (e.g., Alchemy flavor names)
    const std::string& getFunctionalVariant() const { return functionalVariant_; }
    void setFunctionalVariant(const std::string& v) { functionalVariant_ = v; }

private:
    std::shared_ptr<CardRules> rules_;
    std::string name_;
    std::string edition_;
    std::string collectorNumber_;
    std::string artist_;
    std::string functionalVariant_;
    int artIndex_ = 0;
    bool foil_ = false;
};

} // namespace forge

// Hash for PaperCard
namespace std {
template<> struct hash<forge::PaperCard> {
    size_t operator()(const forge::PaperCard& card) const;
};
} // namespace std
