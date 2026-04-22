#pragma once

#include "game/spellability/SpellAbility.h"
#include <string>
#include <memory>

namespace forge {

// SpellAbilityStackInstance: an item on the stack
// Maps to forge.game.spellability.SpellAbilityStackInstance
class SpellAbilityStackInstance {
public:
    SpellAbilityStackInstance() = default;
    explicit SpellAbilityStackInstance(std::unique_ptr<SpellAbility> sa);
    ~SpellAbilityStackInstance() = default;

    // Access the underlying ability
    SpellAbility* getSpellAbility() const { return ability_.get(); }
    SpellAbility* releaseSpellAbility() { return ability_.release(); }

    // Source card
    Card* getSourceCard() const;

    // Activating player
    Player* getActivatingPlayer() const;

    // Targets (delegate to ability)
    TargetChoices& getTargetChoices();
    const TargetChoices& getTargetChoices() const;

    // Type checks (delegate to ability)
    bool isSpell() const;
    bool isAbility() const;
    bool isTrigger() const;
    bool isOptionalTrigger() const;

    // Stack description
    const std::string& getStackDescription() const { return stackDescription_; }
    void setStackDescription(const std::string& desc) { stackDescription_ = desc; }

    // ID
    int getId() const { return id_; }

    // Sub-instance (for charms/modal effects)
    SpellAbilityStackInstance* getSubInstance() const { return subInstance_.get(); }

    std::string toString() const;

private:
    static int nextId_;
    int id_ = 0;
    std::unique_ptr<SpellAbility> ability_;
    std::string stackDescription_;
    std::unique_ptr<SpellAbilityStackInstance> subInstance_;
};

} // namespace forge
