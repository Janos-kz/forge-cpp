#pragma once

#include "game/trigger/Trigger.h"

namespace forge {

// TriggerChangesZone: fires when a card moves between zones
// "When CARDNAME enters the battlefield", "When a creature dies", etc.
// Maps to forge.game.trigger.TriggerChangesZone
class TriggerChangesZone : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerSpellAbilityCastOrCopy: fires when a spell or ability is cast or copied
// "When you cast a spell", "Whenever an instant or sorcery spell enters the stack"
// Maps to forge.game.trigger.TriggerSpellAbilityCastOrCopy
class TriggerSpellAbilityCastOrCopy : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

} // namespace forge
