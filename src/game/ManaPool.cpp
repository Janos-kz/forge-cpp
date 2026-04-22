#include "game/ManaPool.h"
#include "core/ManaCostShard.h"

#include <algorithm>

namespace forge {

int ManaPool::shardIndex(ManaCostShard s) {
    int idx = static_cast<int>(s);
    if (idx >= 0 && idx < NUM_SHARDS) return idx;
    return 0;
}

void ManaPool::addMana(ManaCostShard shard, int amount) {
    if (amount <= 0) return;
    int idx = shardIndex(shard);
    // Ignore X shards (not storable mana)
    if (shard == ManaCostShard::X) return;
    pool_[idx] += amount;
}

void ManaPool::removeMana(ManaCostShard shard, int amount) {
    if (amount <= 0) return;
    int idx = shardIndex(shard);
    pool_[idx] -= amount;
    if (pool_[idx] < 0) pool_[idx] = 0;
}

int ManaPool::getMana(ManaCostShard shard) const {
    int idx = shardIndex(shard);
    if (idx >= 0 && idx < NUM_SHARDS) return pool_[idx];
    return 0;
}

int ManaPool::getTotalMana() const {
    int total = 0;
    for (int i = 0; i < NUM_SHARDS; i++) {
        total += pool_[i];
    }
    return total;
}

bool ManaPool::canPay(const ManaCost& cost) const {
    // Check generic mana
    int genericNeeded = cost.genericMana();

    // Count colored mana available
    int coloredAvailable = 0;

    const auto& shards = cost.getShards();
    for (auto shard : shards) {
        int idx = static_cast<int>(shard);
        if (idx >= NUM_SHARDS) continue;

        int needed = 1; // each shard represents 1 mana of that type
        int available = pool_[idx];

        if (available < needed) {
            // Try to cover shortage with generic mana (from colorless/other sources)
            int shortage = needed - available;
            genericNeeded += shortage;
        }

        // Count colored mana contribution for color requirements
        if (isPureColor(shard)) {
            coloredAvailable += available;
        }
    }

    // Check color profile
    ColorSet profile = getColorProfile();
    if (!cost.isPayableWith(profile)) {
        return false; // Missing required colors
    }

    // Check total mana (including generic)
    int totalAvailable = getTotalMana();
    int totalNeeded = cost.genericMana() + static_cast<int>(cost.getShards().size());

    return totalAvailable >= totalNeeded;
}

void ManaPool::payCost(const ManaCost& cost) {
    // Deduct shard costs first
    const auto& shards = cost.getShards();
    for (auto shard : shards) {
        int idx = static_cast<int>(shard);
        if (idx >= NUM_SHARDS) continue;
        if (pool_[idx] > 0) {
            pool_[idx]--;
        }
    }

    // Deduct generic mana from available pools
    int genericRemaining = cost.genericMana();
    if (genericRemaining > 0) {
        // Remove from any available shards (prefer colorless)
        // First try colorless (Snow/ generic)
        int snowIdx = static_cast<int>(ManaCostShard::C);
        while (genericRemaining > 0 && pool_[snowIdx] > 0) {
            pool_[snowIdx]--;
            genericRemaining--;
        }

        // Then try any remaining shard
        if (genericRemaining > 0) {
            for (int i = 0; i < NUM_SHARDS && genericRemaining > 0; i++) {
                while (pool_[i] > 0 && genericRemaining > 0) {
                    pool_[i]--;
                    genericRemaining--;
                }
            }
        }
    }
}

void ManaPool::clearPool() {
    pool_.fill(0);
}

ColorSet ManaPool::getColorProfile() const {
    uint8_t colors = 0;
    if (pool_[static_cast<int>(ManaCostShard::W)] > 0) colors |= Color::WHITE;
    if (pool_[static_cast<int>(ManaCostShard::U)] > 0) colors |= Color::BLUE;
    if (pool_[static_cast<int>(ManaCostShard::B)] > 0) colors |= Color::BLACK;
    if (pool_[static_cast<int>(ManaCostShard::R)] > 0) colors |= Color::RED;
    if (pool_[static_cast<int>(ManaCostShard::G)] > 0) colors |= Color::GREEN;
    return ColorSet(colors);
}

std::string ManaPool::toString() const {
    if (isEmpty()) return "{}";
    std::string result;
    for (int i = 0; i < NUM_SHARDS; i++) {
        if (pool_[i] > 0) {
            auto shard = static_cast<ManaCostShard>(i);
            result += shardToString(shard);
            if (pool_[i] > 1) result += std::to_string(pool_[i]);
        }
    }
    return "{" + result + "}";
}

bool ManaPool::isEmpty() const {
    return getTotalMana() == 0;
}

} // namespace forge
