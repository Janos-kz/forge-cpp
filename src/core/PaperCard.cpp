#include "core/PaperCard.h"

namespace forge {

PaperCard::PaperCard(std::shared_ptr<CardRules> rules, const std::string& edition,
                     const std::string& collectorNumber, int artIndex)
    : rules_(rules), edition_(edition), collectorNumber_(collectorNumber),
      artIndex_(artIndex) {
    if (rules_) {
        name_ = rules_->getName();
        artist_ = rules_->getArtist();
    }
}

std::string PaperCard::getDisplayName() const {
    if (!functionalVariant_.empty()) {
        return functionalVariant_;
    }
    if (rules_ && !rules_->getMainPart().getFlavorName().empty()) {
        return rules_->getMainPart().getFlavorName();
    }
    return name_;
}

const CardFace& PaperCard::getMainFace() const {
    return rules_->getMainPart();
}

PaperCard PaperCard::getFoilVersion() const {
    PaperCard foil = *this;
    foil.foil_ = true;
    return foil;
}

PaperCard PaperCard::getNonFoilVersion() const {
    PaperCard nonfoil = *this;
    nonfoil.foil_ = false;
    return nonfoil;
}

bool PaperCard::operator<(const PaperCard& o) const {
    if (name_ != o.name_) return name_ < o.name_;
    if (edition_ != o.edition_) return edition_ < o.edition_;
    if (collectorNumber_ != o.collectorNumber_) return collectorNumber_ < o.collectorNumber_;
    return artIndex_ < o.artIndex_;
}

bool PaperCard::operator==(const PaperCard& o) const {
    return name_ == o.name_ && edition_ == o.edition_ &&
           collectorNumber_ == o.collectorNumber_ && artIndex_ == o.artIndex_;
}

std::string PaperCard::getImageKey(bool altState) const {
    std::string key = name_;
    if (!edition_.empty()) {
        key += "." + edition_;
    }
    if (artIndex_ > 0) {
        key += "." + std::to_string(artIndex_);
    }
    if (altState) {
        key += ".alt";
    }
    return key;
}

std::string PaperCard::getSortableName() const {
    std::string result = name_;
    if (!edition_.empty()) {
        result += " (" + edition_ + ")";
    }
    return result;
}

} // namespace forge

// Hash implementation
namespace std {
size_t hash<forge::PaperCard>::operator()(const forge::PaperCard& card) const {
    size_t h1 = hash<string>()(card.getName());
    size_t h2 = hash<string>()(card.getEdition());
    size_t h3 = hash<string>()(card.getCollectorNumber());
    size_t h4 = hash<int>()(card.getArtIndex());
    return h1 ^ (h2 << 1) ^ (h3 << 2) ^ (h3 << 3);
}
} // namespace std
