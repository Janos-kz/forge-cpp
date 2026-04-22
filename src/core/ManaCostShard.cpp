#include "core/ManaCostShard.h"
#include "core/MagicColor.h"

namespace forge {

using MCS = ManaCostShard;

bool isPureColor(MCS s) {
    int v = static_cast<int>(s);
    return v >= 0 && v <= 5;
}

bool isHybrid(MCS s) {
    int v = static_cast<int>(s);
    return v >= 6 && v <= 15;
}

bool isOr2Generic(MCS s) {
    int v = static_cast<int>(s);
    return v >= 16 && v <= 20;
}

bool isOrColorless(MCS s) {
    int v = static_cast<int>(s);
    return v >= 21 && v <= 25;
}

bool isPhyrexian(MCS s) {
    int v = static_cast<int>(s);
    return v >= 26 && v <= 30;
}

bool isSnow(MCS s) { return s == MCS::S; }
bool isX(MCS s) { return s == MCS::X; }

int cmcContribution(MCS s) {
    if (isX(s)) return 0;
    if (isPureColor(s) || isPhyrexian(s) || isSnow(s)) return 1;
    if (isHybrid(s) || isOr2Generic(s) || isOrColorless(s)) return 2;
    return 0;
}

uint8_t getShardColors(MCS s) {
    return getShardColor1(s) | getShardColor2(s);
}

uint8_t getShardColor1(MCS s) {
    switch (s) {
        case MCS::W:     return Color::WHITE;
        case MCS::U:     return Color::BLUE;
        case MCS::B:     return Color::BLACK;
        case MCS::R:     return Color::RED;
        case MCS::G:     return Color::GREEN;
        // Hybrids: return first color
        case MCS::WU:     return Color::WHITE;
        case MCS::WB:     return Color::WHITE;
        case MCS::TWO_W:  return Color::WHITE;
        case MCS::CW:     return Color::WHITE;
        case MCS::WP:     return Color::WHITE;
        case MCS::ONE_W:  return Color::WHITE;
        case MCS::UB:     return Color::BLUE;
        case MCS::UR:     return Color::BLUE;
        case MCS::TWO_U:  return Color::BLUE;
        case MCS::CU:     return Color::BLUE;
        case MCS::UP:     return Color::BLUE;
        case MCS::ONE_U:  return Color::BLUE;
        case MCS::BR:     return Color::BLACK;
        case MCS::BG:     return Color::BLACK;
        case MCS::TWO_B:  return Color::BLACK;
        case MCS::CB:     return Color::BLACK;
        case MCS::BP:     return Color::BLACK;
        case MCS::ONE_B:  return Color::BLACK;
        case MCS::RW:     return Color::RED;
        case MCS::RG:     return Color::RED;
        case MCS::TWO_R:  return Color::RED;
        case MCS::CR:     return Color::RED;
        case MCS::RP:     return Color::RED;
        case MCS::ONE_R:  return Color::RED;
        case MCS::GW:     return Color::GREEN;
        case MCS::GU:     return Color::GREEN;
        case MCS::TWO_G:  return Color::GREEN;
        case MCS::CG:     return Color::GREEN;
        case MCS::GP:     return Color::GREEN;
        case MCS::ONE_G:  return Color::GREEN;
        default:          return 0;
    }
}

uint8_t getShardColor2(MCS s) {
    switch (s) {
        case MCS::WU: return Color::BLUE;
        case MCS::WB: return Color::BLACK;
        case MCS::UB: return Color::BLACK;
        case MCS::UR: return Color::RED;
        case MCS::BR: return Color::RED;
        case MCS::BG: return Color::GREEN;
        case MCS::RW: return Color::WHITE;
        case MCS::RG: return Color::GREEN;
        case MCS::GW: return Color::WHITE;
        case MCS::GU: return Color::BLUE;
        case MCS::CW: return Color::BLUE;
        case MCS::CU: return Color::BLACK;
        case MCS::CB: return Color::RED;
        case MCS::CR: return Color::WHITE;
        case MCS::CG: return Color::GREEN;
        case MCS::ONE_W: return Color::BLUE;
        case MCS::ONE_U: return Color::BLACK;
        case MCS::ONE_B: return Color::RED;
        case MCS::ONE_R: return Color::WHITE;
        case MCS::ONE_G: return Color::WHITE;
        default: return 0;
    }
}

ManaCostShard parseShard(const std::string& s) {
    if (s == "W") return MCS::W;
    if (s == "U") return MCS::U;
    if (s == "B") return MCS::B;
    if (s == "R") return MCS::R;
    if (s == "G") return MCS::G;
    if (s == "C") return MCS::C;
    if (s == "S") return MCS::S;
    if (s == "X") return MCS::X;
    if (s == "W/U" || s == "U/W") return MCS::WU;
    if (s == "W/B" || s == "B/W") return MCS::WB;
    if (s == "U/B" || s == "B/U") return MCS::UB;
    if (s == "U/R" || s == "R/U") return MCS::UR;
    if (s == "B/R" || s == "R/B") return MCS::BR;
    if (s == "B/G" || s == "G/B") return MCS::BG;
    if (s == "R/W" || s == "W/R") return MCS::RW;
    if (s == "R/G" || s == "G/R") return MCS::RG;
    if (s == "G/W" || s == "W/G") return MCS::GW;
    if (s == "G/U" || s == "U/G") return MCS::GU;
    if (s == "2/W" || s == "W/2") return MCS::TWO_W;
    if (s == "2/U" || s == "U/2") return MCS::TWO_U;
    if (s == "2/B" || s == "B/2") return MCS::TWO_B;
    if (s == "2/R" || s == "R/2") return MCS::TWO_R;
    if (s == "2/G" || s == "G/2") return MCS::TWO_G;
    if (s == "C/W" || s == "W/C") return MCS::CW;
    if (s == "C/U" || s == "U/C") return MCS::CU;
    if (s == "C/B" || s == "B/C") return MCS::CB;
    if (s == "C/R" || s == "R/C") return MCS::CR;
    if (s == "C/G" || s == "G/C") return MCS::CG;
    if (s == "W/P" || s == "P/W") return MCS::WP;
    if (s == "U/P" || s == "P/U") return MCS::UP;
    if (s == "B/P" || s == "P/B") return MCS::BP;
    if (s == "R/P" || s == "P/R") return MCS::RP;
    if (s == "G/P" || s == "P/G") return MCS::GP;
    if (s == "1/W" || s == "W/1") return MCS::ONE_W;
    if (s == "1/U" || s == "U/1") return MCS::ONE_U;
    if (s == "1/B" || s == "B/1") return MCS::ONE_B;
    if (s == "1/R" || s == "R/1") return MCS::ONE_R;
    if (s == "1/G" || s == "G/1") return MCS::ONE_G;
    return MCS::INVALID;
}

std::string shardToString(MCS s) {
    switch (s) {
        case MCS::W: return "W";
        case MCS::U: return "U";
        case MCS::B: return "B";
        case MCS::R: return "R";
        case MCS::G: return "G";
        case MCS::C: return "C";
        case MCS::S: return "S";
        case MCS::X: return "X";
        case MCS::WU: return "W/U";
        case MCS::WB: return "W/B";
        case MCS::UB: return "U/B";
        case MCS::UR: return "U/R";
        case MCS::BR: return "B/R";
        case MCS::BG: return "B/G";
        case MCS::RW: return "R/W";
        case MCS::RG: return "R/G";
        case MCS::GW: return "G/W";
        case MCS::GU: return "G/U";
        case MCS::TWO_W: return "2/W";
        case MCS::TWO_U: return "2/U";
        case MCS::TWO_B: return "2/B";
        case MCS::TWO_R: return "2/R";
        case MCS::TWO_G: return "2/G";
        case MCS::CW: return "C/W";
        case MCS::CU: return "C/U";
        case MCS::CB: return "C/B";
        case MCS::CR: return "C/R";
        case MCS::CG: return "C/G";
        case MCS::WP: return "W/P";
        case MCS::UP: return "U/P";
        case MCS::BP: return "B/P";
        case MCS::RP: return "R/P";
        case MCS::GP: return "G/P";
        case MCS::ONE_W: return "1/W";
        case MCS::ONE_U: return "1/U";
        case MCS::ONE_B: return "1/B";
        case MCS::ONE_R: return "1/R";
        case MCS::ONE_G: return "1/G";
        default: return "";
    }
}

} // namespace forge
