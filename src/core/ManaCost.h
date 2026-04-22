#pragma once

#include "core/MagicColor.h"
#include "core/ManaCostShard.h"
#include <string>
#include <vector>
#include <cstdint>

namespace forge {

// ManaCost: immutable mana cost representation
// Composed of generic mana amount + ordered list of ManaCostShard symbols
class ManaCost {
public:
    // Special singletons
    static const ManaCost NO_COST;  // e.g., lands
    static const ManaCost ZERO;     // {0}
    static const ManaCost ONE;      // {1}
    static const ManaCost TWO;      // {2}
    static const ManaCost THREE;    // {3}

    ManaCost() = default;
    explicit ManaCost(int genericMana);
    ManaCost(int genericMana, const std::vector<ManaCostShard>& shards);

    // Parse from string like "{2}{W}{U}{R}" or "2WUR"
    static ManaCost parse(const std::string& s);

    // Query
    bool isEmpty() const;
    int genericMana() const { return genericMana_; }
    int cmc() const;  // Converted Mana Cost
    int totalMana() const;
    int xManaCount() const; // Number of {X} symbols
    bool hasX() const;
    bool hasPhyrexian() const;
    bool hasHybrid() const;
    bool isPhyrexian() const; // All colored costs are phyrexian

    // Color profile
    ColorSet getColorProfile() const;  // Colors that appear in the cost
    uint8_t getColorIntensity() const;  // How many colored symbols
    bool onlyGenericMana() const;

    // Shards
    const std::vector<ManaCostShard>& getShards() const { return shards_; }
    int getShardCount() const { return static_cast<int>(shards_.size()); }

    // Comparison
    bool operator==(const ManaCost& o) const;
    bool operator!=(const ManaCost& o) const { return !(*this == o); }

    // Serialization
    std::string toString() const;  // "2WUR"
    std::string toManaString() const; // "{2}{W}{U}{R}"
    std::string toSimpleString() const; // "2 W U R"

    // Add costs
    static ManaCost add(const ManaCost& a, const ManaCost& b);

    // Check if this cost can be paid with the given color profile
    bool isPayableWith(const ColorSet& colors) const;

private:
    int genericMana_ = 0;
    std::vector<ManaCostShard> shards_;

    static ManaCost makeGeneric(int n);
};

} // namespace forge
