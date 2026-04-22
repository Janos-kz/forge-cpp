#pragma once

#include "game/ability/SpellAbilityEffect.h"

namespace forge {

// Draw effect: "Draw N cards"
// Maps to forge.game.ability.effects.DrawEffect
class DrawEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Draw; }
};

// GainLife effect: "You gain N life"
// Maps to forge.game.ability.effects.LifeGainEffect
class GainLifeEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::GainLife; }
};

// LoseLife effect: "Target player loses N life"
// Maps to forge.game.ability.effects.LifeLoseEffect
class LoseLifeEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::LoseLife; }
};

// DealDamage effect: "Deal N damage to target"
// Maps to forge.game.ability.effects.DamageDealEffect
class DealDamageEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    std::string getStackDescription(SpellAbility* sa) const override;
    ApiType getApiType() const override { return ApiType::DealDamage; }
};

// Destroy effect: "Destroy target permanent"
// Maps to forge.game.ability.effects.DestroyEffect
class DestroyEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Destroy; }
};

// Exile effect: "Exile target card/permanent"
// Maps to forge.game.ability.effects.ExileEffect
class ExileEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Exile; }
};

// Sacrifice effect: "Sacrifice a permanent"
// Maps to forge.game.ability.effects.SacrificeEffect
class SacrificeEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Sacrifice; }
};

// Discard effect: "Target player discards N cards"
// Maps to forge.game.ability.effects.DiscardEffect
class DiscardEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Discard; }
};

// AddCounter effect: "Put N counters on target permanent"
// Maps to forge.game.ability.effects.CountersPutEffect
class AddCounterEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::AddCounter; }
};

// RemoveCounter effect: "Remove N counters from target permanent"
// Maps to forge.game.ability.effects.CountersRemoveEffect
class RemoveCounterEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::RemoveCounter; }
};

// Tap effect: "Tap target permanent"
class TapEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Tap; }
};

// Untap effect: "Untap target permanent"
class UntapEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Untap; }
};

// Pump effect: "Target creature gets +N/+N"
// Maps to forge.game.ability.effects.PumpEffect
class PumpEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Pump; }
};

// Token effect: "Create N tokens"
// Maps to forge.game.ability.effects.TokenEffect
class TokenEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Token; }
};

// Mill effect: "Target player mills N cards"
// Maps to forge.game.ability.effects.MillEffect
class MillEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Mill; }
};

// Scry effect: "Scry N"
// Maps to forge.game.ability.effects.ScryEffect
class ScryEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Scry; }
};

// Shuffle effect: "Shuffle target player's library"
class ShuffleEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Shuffle; }
};

// Reveal effect: "Reveal cards"
// Maps to forge.game.ability.effects.RevealEffect
class RevealEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Reveal; }
};

// Fight effect: "Target creature fights another target creature"
// Maps to forge.game.ability.effects.FightEffect
class FightEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Fight; }
};

// GainControl effect: "Gain control of target permanent"
// Maps to forge.game.ability.effects.GainControlEffect
class GainControlEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::GainControl; }
};

// ChangeZone effect: "Move card from zone A to zone B"
// Maps to forge.game.ability.effects.ChangeZoneEffect
class ChangeZoneEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::ChangeZone; }
};

// Return effect: "Return target permanent to its owner's hand"
// Maps to forge.game.ability.effects.ReturnEffect
class ReturnEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Return; }
};

// SetLife effect: "Target player's life total becomes N"
class SetLifeEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::SetLife; }
};

// PreventDamage effect: "Prevent the next N damage"
class PreventDamageEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::PreventDamage; }
};

// Protection effect: "Target creature gains protection"
// Maps to forge.game.ability.effects.ProtectionEffect
class ProtectionEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Protection; }
};

// Fog effect: "Prevent all combat damage this turn"
// Maps to forge.game.ability.effects.FogEffect
class FogEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Fog; }
};

// Regenerate effect: "Regenerate target creature"
class RegenerateEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Regenerate; }
};

// SetState effect: "Set creature to tapped/untapped/etc."
class SetStateEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::SetState; }
};

// Explore effect: "Target creature explores"
// Maps to forge.game.ability.effects.ExploreEffect
class ExploreEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Explore; }
};

// Investigate effect: "Create a Clue token"
// Maps to forge.game.ability.effects.InvestigateEffect
class InvestigateEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Investigate; }
};

// BecomeMonarch effect: "You become the monarch"
class BecomeMonarchEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::BecomeMonarch; }
};

// Mana effect: "Add mana to your mana pool"
class ManaEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Mana; }
};

// Charm effect: "Choose one — ..."
// Maps to forge.game.ability.effects.CharmEffect
class CharmEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Charm; }
};

// Effect effect: "Create a delayed/replacement effect"
class EffectEffect : public SpellAbilityEffect {
public:
    void resolve(SpellAbility* sa) override;
    ApiType getApiType() const override { return ApiType::Effect; }
};

} // namespace forge
