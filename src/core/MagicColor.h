#pragma once

#include <string>
#include <array>
#include <cstdint>

namespace forge {

// Magic color bit flags
namespace Color {
    constexpr uint8_t WHITE   = 1 << 0; // W
    constexpr uint8_t BLUE    = 1 << 1; // U
    constexpr uint8_t BLACK   = 1 << 2; // B
    constexpr uint8_t RED     = 1 << 3; // R
    constexpr uint8_t GREEN   = 1 << 4; // G
    constexpr uint8_t COLORLESS = 1 << 5;

    // All colors combined
    constexpr uint8_t ALL_COLORS = WHITE | BLUE | BLACK | RED | GREEN;

    // Basic lands for each color
    static constexpr const char* BASIC_LAND_NAME[5] = {
        "Plains", "Island", "Swamp", "Mountain", "Forest"
    };
    static constexpr char COLOR_CHAR[5] = {'W', 'U', 'B', 'R', 'G'};
    static constexpr const char* COLOR_NAME[5] = {
        "White", "Blue", "Black", "Red", "Green"
    };
    static constexpr const char* COLOR_SYMBOL[5] = {
        "{W}", "{U}", "{B}", "{R}", "{G}"
    };
}

// Convert color char to bit
inline uint8_t charToColorBit(char c) {
    switch (c) {
        case 'W': return Color::WHITE;
        case 'U': return Color::BLUE;
        case 'B': return Color::BLACK;
        case 'R': return Color::RED;
        case 'G': return Color::GREEN;
        case 'C': return Color::COLORLESS;
        default:  return 0;
    }
}

inline char colorBitToChar(uint8_t bit) {
    switch (bit) {
        case Color::WHITE:    return 'W';
        case Color::BLUE:     return 'U';
        case Color::BLACK:    return 'B';
        case Color::RED:      return 'R';
        case Color::GREEN:    return 'G';
        case Color::COLORLESS:return 'C';
        default:              return 0;
    }
}

inline const char* colorBitToName(uint8_t bit) {
    switch (bit) {
        case Color::WHITE:    return "White";
        case Color::BLUE:     return "Blue";
        case Color::BLACK:    return "Black";
        case Color::RED:      return "Red";
        case Color::GREEN:    return "Green";
        case Color::COLORLESS:return "Colorless";
        default:              return "";
    }
}

// ColorSet: represents any combination of 0-5 colors as a bitmask
// Uses the ordinal (0-31) to encode all 32 possible combinations
class ColorSet {
public:
    static constexpr int NUM_COMBINATIONS = 32;

    // Named singleton instances for common color combinations
    static const ColorSet EMPTY;
    static const ColorSet WHITE;
    static const ColorSet BLUE;
    static const ColorSet BLACK;
    static const ColorSet RED;
    static const ColorSet GREEN;
    static const ColorSet COLORLESS;
    static const ColorSet ALL;

    constexpr ColorSet() : mask_(0) {}
    constexpr explicit ColorSet(uint8_t mask) : mask_(mask) {}

    // Construct from color character(s), e.g. "WU", "BRG"
    explicit ColorSet(const std::string& s);

    // Query
    bool isEmpty() const { return mask_ == 0; }
    uint8_t mask() const { return mask_; }
    int count() const;
    bool hasColor(uint8_t color) const { return (mask_ & color) != 0; }
    bool hasWhite()   const { return hasColor(Color::WHITE); }
    bool hasBlue()    const { return hasColor(Color::BLUE); }
    bool hasBlack()   const { return hasColor(Color::BLACK); }
    bool hasRed()     const { return hasColor(Color::RED); }
    bool hasGreen()   const { return hasColor(Color::GREEN); }

    // Mutations
    void addColor(uint8_t color) { mask_ |= color; }
    void removeColor(uint8_t color) { mask_ &= ~color; }

    // Set operations
    ColorSet unionWith(const ColorSet& other) const { return ColorSet(mask_ | other.mask_); }
    ColorSet intersectWith(const ColorSet& other) const { return ColorSet(mask_ & other.mask_); }
    ColorSet subtract(const ColorSet& other) const { return ColorSet(mask_ & ~other.mask_); }
    ColorSet complement() const { return ColorSet(Color::ALL_COLORS & ~mask_); }

    // Comparison
    bool operator==(const ColorSet& o) const { return mask_ == o.mask_; }
    bool operator!=(const ColorSet& o) const { return mask_ != o.mask_; }
    bool isSubsetOf(const ColorSet& other) const { return (mask_ & other.mask_) == mask_; }
    bool isSupersetOf(const ColorSet& other) const { return (mask_ | other.mask_) == mask_; }

    // String representation
    std::string toString() const; // e.g. "WU", "BRG"

private:
    uint8_t mask_;
};

} // namespace forge
