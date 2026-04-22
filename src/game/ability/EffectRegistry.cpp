#include "game/ability/EffectRegistry.h"
#include "game/ability/EffectDraw.h"

namespace forge {

std::unordered_map<ApiType, std::unique_ptr<SpellAbilityEffect>> EffectRegistry::effects_;
bool EffectRegistry::initialized_ = false;

void EffectRegistry::initialize() {
    if (initialized_) return;

    // Register all effect implementations
    // Each ApiType maps to a singleton effect instance
    effects_[ApiType::Draw]            = std::make_unique<DrawEffect>();
    effects_[ApiType::GainLife]        = std::make_unique<GainLifeEffect>();
    effects_[ApiType::LoseLife]        = std::make_unique<LoseLifeEffect>();
    effects_[ApiType::DealDamage]      = std::make_unique<DealDamageEffect>();
    effects_[ApiType::DamageAll]       = std::make_unique<DealDamageEffect>();
    effects_[ApiType::DamageYou]       = std::make_unique<DealDamageEffect>();
    effects_[ApiType::Destroy]         = std::make_unique<DestroyEffect>();
    effects_[ApiType::DestroyAll]      = std::make_unique<DestroyEffect>();
    effects_[ApiType::Exile]           = std::make_unique<ExileEffect>();
    effects_[ApiType::Sacrifice]       = std::make_unique<SacrificeEffect>();
    effects_[ApiType::SacrificeAll]    = std::make_unique<SacrificeEffect>();
    effects_[ApiType::Discard]         = std::make_unique<DiscardEffect>();
    effects_[ApiType::AddCounter]      = std::make_unique<AddCounterEffect>();
    effects_[ApiType::PutCounter]      = std::make_unique<AddCounterEffect>();
    effects_[ApiType::PutCounterAll]   = std::make_unique<AddCounterEffect>();
    effects_[ApiType::RemoveCounter]   = std::make_unique<RemoveCounterEffect>();
    effects_[ApiType::RemoveCounterAll]= std::make_unique<RemoveCounterEffect>();
    effects_[ApiType::Tap]             = std::make_unique<TapEffect>();
    effects_[ApiType::TapAll]          = std::make_unique<TapEffect>();
    effects_[ApiType::Untap]           = std::make_unique<UntapEffect>();
    effects_[ApiType::UntapAll]        = std::make_unique<UntapEffect>();
    effects_[ApiType::Pump]            = std::make_unique<PumpEffect>();
    effects_[ApiType::PumpAll]         = std::make_unique<PumpEffect>();
    effects_[ApiType::Token]           = std::make_unique<TokenEffect>();
    effects_[ApiType::Mill]            = std::make_unique<MillEffect>();
    effects_[ApiType::Scry]            = std::make_unique<ScryEffect>();
    effects_[ApiType::Shuffle]         = std::make_unique<ShuffleEffect>();
    effects_[ApiType::Reveal]          = std::make_unique<RevealEffect>();
    effects_[ApiType::RevealHand]      = std::make_unique<RevealEffect>();
    effects_[ApiType::Fight]           = std::make_unique<FightEffect>();
    effects_[ApiType::GainControl]     = std::make_unique<GainControlEffect>();
    effects_[ApiType::GainControlVariant] = std::make_unique<GainControlEffect>();
    effects_[ApiType::ChangeZone]      = std::make_unique<ChangeZoneEffect>();
    effects_[ApiType::ChangeZoneAll]   = std::make_unique<ChangeZoneEffect>();
    effects_[ApiType::Return]          = std::make_unique<ReturnEffect>();
    effects_[ApiType::SetLife]         = std::make_unique<SetLifeEffect>();
    effects_[ApiType::PreventDamage]   = std::make_unique<PreventDamageEffect>();
    effects_[ApiType::Protection]      = std::make_unique<ProtectionEffect>();
    effects_[ApiType::ProtectionAll]   = std::make_unique<ProtectionEffect>();
    effects_[ApiType::Fog]             = std::make_unique<FogEffect>();
    effects_[ApiType::Regenerate]      = std::make_unique<RegenerateEffect>();
    effects_[ApiType::SetState]        = std::make_unique<SetStateEffect>();
    effects_[ApiType::Explore]         = std::make_unique<ExploreEffect>();
    effects_[ApiType::Investigate]     = std::make_unique<InvestigateEffect>();
    effects_[ApiType::BecomeMonarch]   = std::make_unique<BecomeMonarchEffect>();
    effects_[ApiType::Mana]            = std::make_unique<ManaEffect>();
    effects_[ApiType::Charm]           = std::make_unique<CharmEffect>();
    effects_[ApiType::Effect]          = std::make_unique<EffectEffect>();

    initialized_ = true;
}

SpellAbilityEffect* EffectRegistry::getEffect(ApiType api) {
    initialize();
    auto it = effects_.find(api);
    return (it != effects_.end()) ? it->second.get() : nullptr;
}

bool EffectRegistry::hasEffect(ApiType api) {
    initialize();
    return effects_.count(api) > 0;
}

int EffectRegistry::size() {
    initialize();
    return static_cast<int>(effects_.size());
}

} // namespace forge
