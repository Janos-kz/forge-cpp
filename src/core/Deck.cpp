#include "core/Deck.h"
#include "util/TextUtil.h"
#include <sstream>
#include <algorithm>

namespace forge {

// ============================================================================
// CardPool
// ============================================================================

void CardPool::add(const PaperCard& card, int count) {
    if (count <= 0) return;
    const std::string& name = card.getName();
    pool_[name] += count;
}

void CardPool::add(const std::string& cardName, int count) {
    if (count <= 0 || cardName.empty()) return;
    pool_[cardName] += count;
}

void CardPool::remove(const std::string& cardName, int count) {
    auto it = pool_.find(cardName);
    if (it == pool_.end()) return;
    it->second -= count;
    if (it->second <= 0) {
        pool_.erase(it);
    }
}

void CardPool::removeAll(const std::string& cardName) {
    pool_.erase(cardName);
}

void CardPool::clear() {
    pool_.clear();
}

int CardPool::count(const std::string& cardName) const {
    auto it = pool_.find(cardName);
    return (it != pool_.end()) ? it->second : 0;
}

int CardPool::countAll() const {
    int total = 0;
    for (const auto& [name, count] : pool_) {
        total += count;
    }
    return total;
}

bool CardPool::contains(const std::string& cardName) const {
    return pool_.count(cardName) > 0;
}

std::vector<std::string> CardPool::getCardNames() const {
    std::vector<std::string> names;
    names.reserve(pool_.size());
    for (const auto& [name, count] : pool_) {
        names.push_back(name);
    }
    return names;
}

std::vector<std::pair<std::string, int>> CardPool::getEntries() const {
    std::vector<std::pair<std::string, int>> entries;
    entries.reserve(pool_.size());
    for (const auto& [name, count] : pool_) {
        entries.emplace_back(name, count);
    }
    return entries;
}

// ============================================================================
// Deck
// ============================================================================

int Deck::getTotalCount() const {
    int total = 0;
    for (int i = 0; i < static_cast<int>(DeckSection::Count); i++) {
        total += sections_[i].countAll();
    }
    return total;
}

std::string Deck::getCommanderName() const {
    auto names = getSection(DeckSection::Commander).getCardNames();
    return names.empty() ? "" : names[0];
}

std::string Deck::getConformanceProblem(DeckFormat format) const {
    int mainSize = getMainCount();
    int sideSize = getSideboardCount();

    switch (format) {
        case DeckFormat::Constructed:
            if (mainSize < 60) return "Main deck must have at least 60 cards (has " +
                                    std::to_string(mainSize) + ")";
            if (sideSize > 15) return "Sideboard must have at most 15 cards (has " +
                                    std::to_string(sideSize) + ")";
            break;

        case DeckFormat::Commander:
            if (!hasCommander()) return "Commander format requires a commander";
            if (mainSize != 100) return "Commander format requires exactly 100 cards (has " +
                                       std::to_string(mainSize) + ")";
            // Check singleton (max 1 of each card except basic lands)
            // TODO: implement singleton check with CardDb
            break;

        case DeckFormat::Oathbreaker:
            if (mainSize != 60) return "Oathbreaker format requires exactly 60 cards";
            break;

        case DeckFormat::Brawl:
            if (mainSize != 60) return "Brawl format requires exactly 60 cards";
            if (!hasCommander()) return "Brawl format requires a commander";
            break;

        case DeckFormat::Pauper:
            if (mainSize < 60) return "Pauper format requires at least 60 cards";
            // TODO: check that all cards are commons
            break;

        case DeckFormat::Limited:
            if (mainSize < 40) return "Limited format requires at least 40 cards";
            break;

        default:
            break;
    }

    return ""; // No problem found
}

std::string Deck::toString() const {
    std::ostringstream oss;

    oss << "Name: " << name_ << "\n";
    if (!comment_.empty()) {
        oss << "Comment: " << comment_ << "\n";
    }

    // Main deck
    oss << "[Main]\n";
    for (const auto& [name, count] : getMain().getEntries()) {
        oss << count << " " << name << "\n";
    }

    // Sideboard
    if (getSideboard().countAll() > 0) {
        oss << "\n[Sideboard]\n";
        for (const auto& [name, count] : getSideboard().getEntries()) {
            oss << count << " " << name << "\n";
        }
    }

    // Commander
    if (hasCommander()) {
        oss << "\n[Commander]\n";
        for (const auto& [name, count] : getCommander().getEntries()) {
            oss << count << " " << name << "\n";
        }
    }

    return oss.str();
}

bool Deck::operator==(const Deck& o) const {
    if (name_ != o.name_) return false;
    for (int i = 0; i < static_cast<int>(DeckSection::Count); i++) {
        if (sections_[i].getAll() != o.sections_[i].getAll()) return false;
    }
    return true;
}

} // namespace forge
