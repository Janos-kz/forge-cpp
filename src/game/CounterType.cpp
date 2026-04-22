#include "game/CounterType.h"

namespace forge {
namespace CounterType {

std::string getName(int type) {
    switch (type) {
        case P1P1: return "+1/+1";
        case M1M1: return "-1/-1";
        case P0P1: return "+0/+1";
        case P1P0: return "+1/+0";
        case M0M1: return "-0/-1";
        case M1M0: return "-1/-0";
        case P0P2: return "+0/+2";
        case P2P0: return "+2/+0";
        case P1P2: return "+1/+2";
        case P2P2: return "+2/+2";
        case M0M2: return "-0/-2";
        case M2M1: return "-2/-1";
        case M2M2: return "-2/-2";
        case LOYALTY: return "Loyalty";
        case DEFENSE: return "Defense";
        case ENERGY: return "Energy";
        case POISON: return "Poison";
        case EXPERIENCE: return "Experience";
        case RAD: return "Rad";
        case TICKET: return "Ticket";
        case LORE: return "Lore";
        case QUEST: return "Quest";
        case CHARGE: return "Charge";
        case SHIELD: return "Shield";
        case FINALITY: return "Finality";
        case STUN: return "Stun";
        case TIME: return "Time";
        case LEVEL: return "Level";
        case WARD: return "Ward";
        case TRAINING: return "Training";
        case MANA: return "Mana";
        case TREASURE: return "Treasure";
        case FOOD: return "Food";
        case CLUE: return "Clue";
        case INCUBATION: return "Incubation";
        case PLOT: return "Plot";
        case K_FLYING: return "Flying";
        case K_FIRST_STRIKE: return "First Strike";
        case K_DOUBLE_STRIKE: return "Double Strike";
        case K_DEATHTOUCH: return "Deathtouch";
        case K_HASTE: return "Haste";
        case K_HEXPROOF: return "Hexproof";
        case K_INDESTRUCTIBLE: return "Indestructible";
        case K_LIFELINK: return "Lifelink";
        case K_MENACE: return "Menace";
        case K_REACH: return "Reach";
        case K_SHADOW: return "Shadow";
        case K_TRAMPLE: return "Trample";
        case K_VIGILANCE: return "Vigilance";
        default: return "Unknown";
    }
}

bool isPTCounter(int type) {
    return type >= P1P1 && type <= M2M2;
}

bool isKeywordCounter(int type) {
    return type >= K_FLYING && type <= K_VIGILANCE;
}

int getPowerModifier(int type) {
    switch (type) {
        case P1P1: case P1P0: case P1P2: case P2P0: case P2P2: return 1;
        case M1M1: case M1M0: case M2M1: case M2M2: return -1;
        case P0P1: case P0P2: return 0;
        case M0M1: case M0M2: return 0;
        default: return 0;
    }
}

int getToughnessModifier(int type) {
    switch (type) {
        case P1P1: case P0P1: case P1P2: case P2P2: return 1;
        case M1M1: case M0M1: case M0M2: case M2M2: return -1;
        case P1P0: case P2P0: return 0;
        case M1M0: case M2M1: return 0;
        default: return 0;
    }
}

} // namespace CounterType
} // namespace forge
