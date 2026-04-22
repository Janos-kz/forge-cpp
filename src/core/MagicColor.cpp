#include "core/MagicColor.h"
#include <algorithm>

namespace forge {

// Static singleton instances
const ColorSet ColorSet::EMPTY     (0);
const ColorSet ColorSet::WHITE     (Color::WHITE);
const ColorSet ColorSet::BLUE      (Color::BLUE);
const ColorSet ColorSet::BLACK     (Color::BLACK);
const ColorSet ColorSet::RED       (Color::RED);
const ColorSet ColorSet::GREEN     (Color::GREEN);
const ColorSet ColorSet::COLORLESS (Color::COLORLESS);
const ColorSet ColorSet::ALL       (Color::ALL_COLORS);

ColorSet::ColorSet(const std::string& s) : mask_(0) {
    for (char c : s) {
        mask_ |= charToColorBit(c);
    }
}

int ColorSet::count() const {
    int n = 0;
    uint8_t m = mask_;
    while (m) {
        n += m & 1;
        m >>= 1;
    }
    return n;
}

std::string ColorSet::toString() const {
    if (isEmpty()) return "C";
    std::string result;
    for (int i = 0; i < 5; i++) {
        if (hasColor(1 << i)) {
            result += Color::COLOR_CHAR[i];
        }
    }
    if (result.empty() && hasColor(Color::COLORLESS)) {
        return "C";
    }
    return result;
}

} // namespace forge
