#pragma once

#include "game/trigger/Trigger.h"

namespace forge {

// TriggerAttacks: fires when a creature attacks
// "Whenever CARDNAME attacks", "Whenever a creature you control attacks"
class TriggerAttacks : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerDamageDone: fires when damage is dealt
// "Whenever CARDNAME deals damage", "Whenever a source deals damage"
class TriggerDamageDone : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerLifeGained: fires when life is gained
// "Whenever you gain life", "Whenever a player gains life"
class TriggerLifeGained : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerDestroyed: fires when a permanent is destroyed
// "When CARDNAME dies", "When a creature dies"
class TriggerDestroyed : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerPhase: fires at the beginning/end of a phase
// "At the beginning of your upkeep", "At the beginning of combat"
class TriggerPhase : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerDrawn: fires when a card is drawn
// "Whenever you draw a card", "Whenever a player draws a card"
class TriggerDrawn : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerTaps: fires when a permanent becomes tapped
class TriggerTaps : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerUntaps: fires when a permanent becomes untapped
class TriggerUntaps : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerTokenCreated: fires when a token is created
class TriggerTokenCreated : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerBecomeMonarch: fires when a player becomes the monarch
class TriggerBecomeMonarch : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerExplores: fires when a creature explores
class TriggerExplores : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerScry: fires when a player scrys
class TriggerScry : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerTransformed: fires when a permanent transforms
class TriggerTransformed : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerAlways: state triggers that fire continuously
// "Enchant creature with the greatest power"
class TriggerAlways : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerCounterAdded: fires when counters are placed
class TriggerCounterAdded : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

// TriggerFight: fires when a creature fights
class TriggerFight : public Trigger {
public:
    bool performTest(const RunParams& runParams) const override;
    void setTriggeringObjects(SpellAbility* sa, const RunParams& runParams) const override;
    std::string getImportantStackObjects(SpellAbility* sa) const override;
};

} // namespace forge
