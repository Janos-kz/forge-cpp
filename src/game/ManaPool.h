#pragma once

#include "core/ManaCost.h"
#include "core/MagicColor.h"

#include <array>
#include <string>

namespace forge {

// ManaPool: tracks available mana for a player
// Maps to forge.game.player.ManaPool
//
// Mana empties at the end of each step and phase (CR 106.4).
// Provides ability to check if a ManaCost can be paid, and to deduct cost.
class ManaPool {
public:
    ManaPool() = default;

    // Add mana of a specific shard type
    void addMana(ManaCostShard shard, int amount = 1);

    // Remove mana of a specific shard type
    void removeMana(ManaCostShard shard, int amount = 1);

    // Query mana available for a shard
    int getMana(ManaCostShard shard) const;

    // Total mana available (sum of all shards)
    int getTotalMana() const;

    // Check if a ManaCost can be paid from this pool
    bool canPay(const ManaCost& cost) const;

    // Pay a ManaCost from this pool — deducts the cost
    void payCost(const ManaCost& cost);

    // Empty the pool
    void clearPool();

    // Get the color profile of available mana (for isPayableWith checks)
    ColorSet getColorProfile() const;

    // String representation
    std::string toString() const;

    bool isEmpty() const;

private:
    // Indexed by ManaCostShard enum value (0-37)
    static constexpr int NUM_SHARDS = 38;
    std::array<int, NUM_SHARDS> pool_{};

    // Convert shard index to enum
    static int shardIndex(ManaCostShard s);
};

} // namespace forge
