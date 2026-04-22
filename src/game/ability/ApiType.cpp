#include "game/ability/ApiType.h"

namespace forge {

ApiType parseApiType(const std::string& s) {
    // Normalize to uppercase
    std::string upper(s);
    for (auto& c : upper) c = toupper(c);

    // Common mappings from card script prefixes
    if (upper == "SP") return ApiType::Effect; // generic spell
    if (upper == "DB") return ApiType::DealDamage; // damage spell
    if (upper == "AB") return ApiType::AbilityActivated;
    if (upper == "ST") return ApiType::Tap;
    if (upper == "UNTAP") return ApiType::Untap;
    if (upper == "DRAW") return ApiType::Draw;
    if (upper == "DISCARD") return ApiType::Discard;
    if (upper == "DESTROY") return ApiType::Destroy;
    if (upper == "EXILE") return ApiType::Exile;
    if (upper == "GAINLIFE") return ApiType::GainLife;
    if (upper == "LOSELIFE") return ApiType::LoseLife;
    if (upper == "MILL") return ApiType::Mill;
    if (upper == "SCRY") return ApiType::Scry;
    if (upper == "TOKEN") return ApiType::Token;
    if (upper == "PUMP") return ApiType::Pump;
    if (upper == "REGENERATE") return ApiType::Regenerate;
    if (upper == "REVEAL") return ApiType::Reveal;
    if (upper == "COUNTER") return ApiType::AddCounter;
    if (upper == "CHOOSECOLOR") return ApiType::ChooseColor;
    if (upper == "CHOOSETYPE") return ApiType::ChooseType;
    if (upper == "CHOOSENUMBER") return ApiType::ChooseNumber;
    if (upper == "CHOOSEPLAYER") return ApiType::ChoosePlayer;
    if (upper == "CHOOSECARD") return ApiType::ChooseCard;
    if (upper == "SACRIFICE") return ApiType::Sacrifice;
    if (upper == "FIGHT") return ApiType::Fight;
    if (upper == "PROTECTION") return ApiType::Protection;
    if (upper == "FOG") return ApiType::Fog;
    if (upper == "GAINCONTROL") return ApiType::GainControl;
    if (upper == "CHANGEZONE") return ApiType::ChangeZone;
    if (upper == "MANA") return ApiType::Mana;
    if (upper == "ADDCT") return ApiType::PutCounter;
    if (upper == "REMCT") return ApiType::RemoveCounter;
    if (upper == "PROLIFERATE") return ApiType::Proliferate;
    if (upper == "SETLIFE") return ApiType::SetLife;
    if (upper == "SHUFFLE") return ApiType::Shuffle;
    if (upper == "EXPLORE") return ApiType::Explore;
    if (upper == "INVESTIGATE") return ApiType::Investigate;
    if (upper == "SURVEIL") return ApiType::Surveil;
    if (upper == "VENTURE") return ApiType::Venture;
    if (upper == "CLONE") return ApiType::Clone;
    if (upper == "CHARM") return ApiType::Charm;
    if (upper == "WINS") return ApiType::WinsGame;
    if (upper == "LOSE") return ApiType::LosesGame;
    if (upper == "FLIPCOIN") return ApiType::FlipCoin;
    if (upper == "ROLLDICE") return ApiType::RollDice;
    if (upper == "DELAYEDTRIGGER") return ApiType::DelayedTrigger;
    if (upper == "IMMEDIATETRIGGER") return ApiType::ImmediateTrigger;
    if (upper == "STORESVAR") return ApiType::StoreSVar;
    if (upper == "ATTACH") return ApiType::Attach;
    if (upper == "LEARN") return ApiType::Learn;
    if (upper == "DISCOVER") return ApiType::Discover;
    if (upper == "SEEK") return ApiType::Seek;
    if (upper == "GOAD") return ApiType::Goad;
    if (upper == "PREVENTDAMAGE") return ApiType::PreventDamage;
    if (upper == "EQUIP") return ApiType::Attach;

    return ApiType::Effect; // default fallback
}

} // namespace forge
