#include "core/ManaCost.h"
#include "core/ManaCostShard.h"
#include <algorithm>
#include <sstream>

namespace forge {

const ManaCost ManaCost::NO_COST;
const ManaCost ManaCost::ZERO  = ManaCost(0);
const ManaCost ManaCost::ONE   = ManaCost(1);
const ManaCost ManaCost::TWO   = ManaCost(2);
const ManaCost ManaCost::THREE = ManaCost(3);

ManaCost::ManaCost(int genericMana) : genericMana_(genericMana) {}

ManaCost::ManaCost(int genericMana, const std::vector<ManaCostShard>& shards)
    : genericMana_(genericMana), shards_(shards) {}

bool ManaCost::isEmpty() const {
    return genericMana_ == 0 && shards_.empty();
}

int ManaCost::cmc() const {
    int total = genericMana_;
    for (auto shard : shards_) {
        total += ::forge::cmcContribution(shard);
    }
    return total;
}

int ManaCost::totalMana() const {
    return cmc() + xManaCount() * 0; // X contributes 0 to CMC
}

int ManaCost::xManaCount() const {
    int count = 0;
    for (auto shard : shards_) {
        if (::forge::isX(shard)) count++;
    }
    return count;
}

bool ManaCost::hasX() const { return xManaCount() > 0; }

bool ManaCost::hasPhyrexian() const {
    for (auto shard : shards_) {
        if (::forge::isPhyrexian(shard)) return true;
    }
    return false;
}

bool ManaCost::hasHybrid() const {
    for (auto shard : shards_) {
        if (::forge::isHybrid(shard)) return true;
    }
    return false;
}

bool ManaCost::isPhyrexian() const {
    for (auto shard : shards_) {
        if (!::forge::isPhyrexian(shard) && !::forge::isX(shard)) return false;
    }
    return !shards_.empty();
}

ColorSet ManaCost::getColorProfile() const {
    uint8_t mask = 0;
    for (auto shard : shards_) {
        mask |= getShardColors(shard);
    }
    return ColorSet(mask);
}

uint8_t ManaCost::getColorIntensity() const {
    int count = 0;
    for (auto shard : shards_) {
        if (!isX(shard)) count++;
    }
    return static_cast<uint8_t>(count);
}

bool ManaCost::onlyGenericMana() const {
    return shards_.empty();
}

bool ManaCost::operator==(const ManaCost& o) const {
    return genericMana_ == o.genericMana_ && shards_ == o.shards_;
}

ManaCost ManaCost::makeGeneric(int n) {
    return ManaCost(n);
}

ManaCost ManaCost::add(const ManaCost& a, const ManaCost& b) {
    ManaCost result(a.genericMana_ + b.genericMana_);
    result.shards_ = a.shards_;
    result.shards_.insert(result.shards_.end(), b.shards_.begin(), b.shards_.end());
    return result;
}

bool ManaCost::isPayableWith(const ColorSet& colors) const {
    for (auto shard : shards_) {
        if (::forge::isX(shard)) continue;
        if (::forge::isPureColor(shard) || ::forge::isPhyrexian(shard)) {
            if (!colors.hasColor(::forge::getShardColor1(shard))) return false;
        } else if (::forge::isHybrid(shard)) {
            if (!colors.hasColor(getShardColor1(shard)) &&
                !colors.hasColor(getShardColor2(shard))) {
                return false;
            }
        }
        // Or 2 generic and or colorless are always payable (you can pay 2/C)
    }
    return true;
}

ManaCost ManaCost::parse(const std::string& s) {
    ManaCost cost;

    if (s.empty() || s == "no cost" || s == "0") {
        return cost;
    }

    size_t i = 0;
    while (i < s.size()) {
        // Parse {xxx} notation
        if (s[i] == '{') {
            size_t end = s.find('}', i);
            if (end == std::string::npos) break;
            std::string symbol = s.substr(i + 1, end - i - 1);

            // Check for X
            if (symbol == "X") {
                cost.shards_.push_back(ManaCostShard::X);
            }
            // Check for numeric
            else if (!symbol.empty() && symbol[0] >= '0' && symbol[0] <= '9') {
                // Could be a number like "2" or "15" or "2/W"
                size_t slashPos = symbol.find('/');
                if (slashPos != std::string::npos) {
                    // Hybrid or phyrexian notation: 2/W, W/P, etc.
                    ManaCostShard shard = parseShard(symbol);
                    if (shard != ManaCostShard::INVALID) {
                        cost.shards_.push_back(shard);
                    }
                } else {
                    // Plain numeric
                    cost.genericMana_ += std::stoi(symbol);
                }
            }
            // Check for color or hybrid
            else {
                size_t slashPos = symbol.find('/');
                if (slashPos != std::string::npos) {
                    // Hybrid: W/U, B/R, etc.
                    ManaCostShard shard = parseShard(symbol);
                    if (shard != ManaCostShard::INVALID) {
                        cost.shards_.push_back(shard);
                    }
                } else {
                    // Single color or snow
                    ManaCostShard shard = parseShard(symbol);
                    if (shard != ManaCostShard::INVALID) {
                        cost.shards_.push_back(shard);
                    }
                }
            }
            i = end + 1;
        }
        // Parse bare notation (without braces): "2WUR"
        else if (s[i] >= '0' && s[i] <= '9') {
            size_t numStart = i;
            while (i < s.size() && s[i] >= '0' && s[i] <= '9') i++;
            cost.genericMana_ += std::stoi(s.substr(numStart, i - numStart));
        }
        else {
            // Single color char
            std::string single(1, s[i]);
            ManaCostShard shard = parseShard(single);
            if (shard != ManaCostShard::INVALID) {
                cost.shards_.push_back(shard);
            }
            i++;
        }
    }

    return cost;
}

std::string ManaCost::toString() const {
    std::string result;
    if (genericMana_ > 0) {
        result += std::to_string(genericMana_);
    }
    for (auto shard : shards_) {
        result += shardToString(shard);
    }
    return result;
}

std::string ManaCost::toManaString() const {
    std::string result;
    if (genericMana_ > 0) {
        result += "{" + std::to_string(genericMana_) + "}";
    }
    for (auto shard : shards_) {
        std::string s = shardToString(shard);
        if (!s.empty()) {
            result += "{" + s + "}";
        }
    }
    return result;
}

std::string ManaCost::toSimpleString() const {
    std::string result;
    if (genericMana_ > 0) {
        result += std::to_string(genericMana_);
    }
    for (size_t i = 0; i < shards_.size(); i++) {
        if (i > 0 || genericMana_ > 0) result += " ";
        std::string s = shardToString(shards_[i]);
        if (!s.empty()) result += s;
    }
    return result;
}

} // namespace forge
