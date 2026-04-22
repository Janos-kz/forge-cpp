#pragma once

#include "core/CardFace.h"
#include "core/CardEnums.h"
#include "core/ManaCost.h"
#include "core/MagicColor.h"
#include "core/CardType.h"

#include <string>
#include <vector>
#include <memory>

namespace forge {

// CardRules: the complete rules definition of a card as parsed from its script file
// One per unique card name. Contains 1-7 CardFace instances for multi-faced cards.
class CardRules {
public:
    CardRules() = default;

    // Face access
    CardFace& getMainPart() { return faces_[0]; }
    const CardFace& getMainPart() const { return faces_[0]; }

    CardFace& getOtherPart() { return faces_[1]; }
    const CardFace& getOtherPart() const { return faces_[1]; }

    // Specialize faces (indices 2-6)
    CardFace& getSpecializeFace(int index);
    const CardFace& getSpecializeFace(int index) const;

    size_t getNumFaces() const { return faces_.size(); }
    bool isMultiFaced() const { return faces_.size() > 1; }

    const CardFace& getFace(size_t index) const { return faces_[index]; }
    CardFace& getFace(size_t index) { return faces_[index]; }

    // Name (convenience: name of main face)
    const std::string& getName() const { return faces_[0].getName(); }
    std::string getDisplayName() const;

    // Card type (from main face)
    const CardType& getType() const { return faces_[0].getType(); }

    // Mana cost
    const ManaCost& getManaCost() const { return faces_[0].getManaCost(); }

    // Color identity (CR 903.4 compliant)
    ColorSet getColorIdentity() const;
    ColorSet getColor() const;

    // Split type
    CardSplitType getSplitType() const { return splitType_; }
    void setSplitType(CardSplitType t) { splitType_ = t; }

    // Rarity
    CardRarity getRarity() const { return rarity_; }
    void setRarity(CardRarity r) { rarity_ = r; }

    // Set code
    const std::string& getSetCode() const { return setCode_; }
    void setSetCode(const std::string& code) { setCode_ = code; }

    // Collector number
    const std::string& getCollectorNumber() const { return collectorNumber_; }
    void setCollectorNumber(const std::string& num) { collectorNumber_ = num; }

    // Artist
    const std::string& getArtist() const { return artist_; }
    void setArtist(const std::string& a) { artist_ = a; }

    // Meld partner
    const std::string& getMeldWith() const { return meldWith_; }
    void setMeldWith(const std::string& name) { meldWith_ = name; }

    // Hand/Life modifiers (for Vanguard)
    int getDeltaHand() const { return deltaHand_; }
    void setDeltaHand(int d) { deltaHand_ = d; }
    int getDeltaLife() const { return deltaLife_; }
    void setDeltaLife(int d) { deltaLife_ = d; }

    // Commander validation
    bool canBeCommander() const;
    bool canBeOathbreaker() const;

    // Queries
    bool isInstant() const { return faces_[0].getType().isInstant(); }
    bool isSorcery() const { return faces_[0].getType().isSorcery(); }
    bool isCreature() const { return faces_[0].getType().isCreature(); }
    bool isLand() const { return faces_[0].getType().isLand(); }
    bool isArtifact() const { return faces_[0].getType().isArtifact(); }
    bool isEnchantment() const { return faces_[0].getType().isEnchantment(); }
    bool isPlaneswalker() const { return faces_[0].getType().isPlaneswalker(); }
    bool isBattle() const { return faces_[0].getType().isBattle(); }
    bool isPermanent() const { return faces_[0].getType().isPermanent(); }

    // AI hints
    bool isRemovedFromAIDecks() const { return removedFromAiDecks_; }
    bool isRemovedFromRandomDecks() const { return removedFromRandomDecks_; }
    void setRemovedFromAIDecks(bool v) { removedFromAiDecks_ = v; }
    void setRemovedFromRandomDecks(bool v) { removedFromRandomDecks_ = v; }

    // Deck hints
    const std::string& getDeckNeeds() const { return deckNeeds_; }
    const std::string& getDeckHas() const { return deckHas_; }
    void setDeckNeeds(const std::string& n) { deckNeeds_ = n; }
    void setDeckHas(const std::string& h) { deckHas_ = h; }

    // Placeholder faces (for CopyFaceFrom)
    const std::map<std::string, CardFace>& getPlaceholderFaces() const { return placeholderFaces_; }
    void addPlaceholderFace(const std::string& name, const CardFace& face) {
        placeholderFaces_[name] = face;
    }

    // Debug
    std::string toString() const;

    // ========== Card Script Parser ==========
    // Parse a card script file into CardRules
    static CardRules parseFromFile(const std::string& filename);
    static CardRules parseFromString(const std::string& content);

private:
    void parseContent(const std::string& content);
    void parseLine(const std::string& key, const std::string& value);

    std::vector<CardFace> faces_;
    CardSplitType splitType_ = CardSplitType::None;
    CardRarity rarity_ = CardRarity::Unknown;
    std::string setCode_;
    std::string collectorNumber_;
    std::string artist_;
    std::string meldWith_;
    int deltaHand_ = 0;
    int deltaLife_ = 0;

    bool removedFromAiDecks_ = false;
    bool removedFromRandomDecks_ = false;
    std::string deckNeeds_;
    std::string deckHas_;

    std::map<std::string, CardFace> placeholderFaces_;

    size_t currentFaceIndex_ = 0; // Track which face we're parsing (for multi-face)
};

} // namespace forge
