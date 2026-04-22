#pragma once

namespace forge {

class Card;
class Player;

// DamageShield: lightweight prevention shield on GameAction
// amount = 0 means unlimited (e.g., Fog)
struct DamageShield {
    Card* targetCard = nullptr;       // null = global
    Player* targetPlayer = nullptr;   // null = global
    int amount = 0;                   // 0 = unlimited
    bool combatOnly = false;          // true = only prevent combat damage
};

// RegenShield: regeneration shield on GameAction
struct RegenShield {
    Card* target = nullptr;
};

} // namespace forge
