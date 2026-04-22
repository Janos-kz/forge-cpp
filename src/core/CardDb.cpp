#include "core/CardDb.h"
#include "util/FileUtil.h"
#include "util/TextUtil.h"
#include <filesystem>
#include <fstream>
#include <algorithm>

namespace forge {

void CardDb::addCard(const PaperCard& card) {
    if (!card.isValid()) return;

    const std::string& name = card.getName();

    // Store the rules reference
    if (card.getRules() && !rulesByName_.count(name)) {
        rulesByName_[name] = card.getRules();
    }

    // Store unique card (first printing wins)
    if (!uniqueCards_.count(name)) {
        uniqueCards_[name] = card;
    }

    // Store all printings
    allCards_.push_back(card);
    cardsByName_[name].push_back(card);

    // Track by set
    if (!card.getEdition().empty()) {
        cardsBySet_[card.getEdition()].push_back(name);
    }

    // Update art tracking
    std::string setKey = name + "|" + card.getEdition();
    artIds_[setKey] = std::max(artIds_[setKey], card.getArtIndex());
}

PaperCard CardDb::addCardFromRules(std::shared_ptr<CardRules> rules,
                                    const std::string& edition,
                                    const std::string& collectorNumber,
                                    int artIndex) {
    PaperCard card(rules, edition, collectorNumber, artIndex);
    addCard(card);
    return card;
}

std::vector<PaperCard> CardDb::getCardsByName(const std::string& name) const {
    auto it = cardsByName_.find(name);
    if (it != cardsByName_.end()) {
        return it->second;
    }
    return {};
}

const PaperCard* CardDb::getCard(const std::string& name) const {
    auto it = uniqueCards_.find(name);
    if (it != uniqueCards_.end()) {
        return &it->second;
    }

    // Fall back to first printing in allCards
    auto nameIt = cardsByName_.find(name);
    if (nameIt != cardsByName_.end() && !nameIt->second.empty()) {
        return &nameIt->second[0];
    }
    return nullptr;
}

PaperCard* CardDb::getCardMutable(const std::string& name) {
    auto it = uniqueCards_.find(name);
    if (it != uniqueCards_.end()) {
        return &it->second;
    }
    return nullptr;
}

const PaperCard* CardDb::getCard(const std::string& name, const std::string& edition,
                                  int artIndex) const {
    auto nameIt = cardsByName_.find(name);
    if (nameIt == cardsByName_.end()) return nullptr;

    for (const auto& card : nameIt->second) {
        if (card.getEdition() == edition && card.getArtIndex() == artIndex) {
            return &card;
        }
    }
    return nullptr;
}

const PaperCard* CardDb::getCard(const std::string& name, const std::string& edition,
                                  const std::string& collectorNumber) const {
    auto nameIt = cardsByName_.find(name);
    if (nameIt == cardsByName_.end()) return nullptr;

    for (const auto& card : nameIt->second) {
        if (card.getEdition() == edition && card.getCollectorNumber() == collectorNumber) {
            return &card;
        }
    }
    return nullptr;
}

const CardRules* CardDb::getCardRules(const std::string& name) const {
    auto it = rulesByName_.find(name);
    if (it != rulesByName_.end()) {
        return it->second.get();
    }
    return nullptr;
}

std::shared_ptr<CardRules> CardDb::getCardRulesShared(const std::string& name) const {
    auto it = rulesByName_.find(name);
    if (it != rulesByName_.end()) {
        return it->second;
    }
    return nullptr;
}

std::vector<std::string> CardDb::getAllCardNames() const {
    std::vector<std::string> names;
    names.reserve(uniqueCards_.size());
    for (const auto& [name, card] : uniqueCards_) {
        names.push_back(name);
    }
    return names;
}

std::vector<PaperCard> CardDb::findCards(std::function<bool(const PaperCard&)> predicate) const {
    std::vector<PaperCard> result;
    for (const auto& card : allCards_) {
        if (predicate(card)) {
            result.push_back(card);
        }
    }
    return result;
}

std::vector<PaperCard> CardDb::findByColor(const ColorSet& color) const {
    return findCards([&color](const PaperCard& card) {
        if (!card.getRules()) return false;
        return card.getRules()->getColor().isSupersetOf(color);
    });
}

std::vector<PaperCard> CardDb::findByType(CoreType type) const {
    return findCards([type](const PaperCard& card) {
        if (!card.getRules()) return false;
        return card.getRules()->getType().hasCoreType(type);
    });
}

std::vector<PaperCard> CardDb::findByCmc(int cmc) const {
    return findCards([cmc](const PaperCard& card) {
        if (!card.getRules()) return false;
        return card.getRules()->getManaCost().cmc() == cmc;
    });
}

std::vector<PaperCard> CardDb::findByRarity(CardRarity rarity) const {
    return findCards([rarity](const PaperCard& card) {
        return card.getRarity() == rarity;
    });
}

std::vector<PaperCard> CardDb::findBySet(const std::string& setCode) const {
    std::string resolved = resolveSetAlias(setCode);
    auto it = cardsBySet_.find(resolved);
    if (it == cardsBySet_.end()) return {};

    std::vector<PaperCard> result;
    for (const auto& name : it->second) {
        const PaperCard* card = getCard(name, resolved);
        if (card) result.push_back(*card);
    }
    return result;
}

void CardDb::addSetAlias(const std::string& alias, const std::string& realSetCode) {
    setAliases_[alias] = realSetCode;
}

std::string CardDb::resolveSetAlias(const std::string& code) const {
    auto it = setAliases_.find(code);
    return (it != setAliases_.end()) ? it->second : code;
}

int CardDb::loadCardFromFile(const std::string& filePath) {
    auto rules = std::make_shared<CardRules>(CardRules::parseFromFile(filePath));
    if (!rules || rules->getName().empty()) {
        return 0;
    }

    addCardFromRules(rules);
    return 1;
}

int CardDb::loadCardsFromFolder(const std::string& folderPath) {
    if (!std::filesystem::exists(folderPath)) {
        return 0;
    }

    int loaded = 0;
    namespace fs = std::filesystem;

    for (const auto& entry : fs::recursive_directory_iterator(folderPath)) {
        if (!entry.is_regular_file()) continue;

        const auto& path = entry.path();
        if (path.extension() == ".txt") {
            loaded += loadCardFromFile(path.string());
        }
    }

    return loaded;
}

void CardDb::chooseBestPrinting(const std::string& name) {
    auto it = cardsByName_.find(name);
    if (it == cardsByName_.end() || it->second.empty()) return;

    const PaperCard& best = it->second[0]; // First one is the best (by insertion order / art preference)
    uniqueCards_[name] = best;
}

} // namespace forge
