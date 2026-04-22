#pragma once

#include <string>

namespace forge {

class Card;

// CardFactory: entry point for building runtime ability objects from card scripts
// Call buildAbilities() after Card construction from PaperCard
namespace CardFactory {

// Build all SpellAbilities, Triggers, ReplacementEffects, and StaticAbilities
// for all states of the given card. Call after Card(int, shared_ptr<PaperCard>, Game*)
// constructor has been invoked.
void buildAbilities(Card* card);

} // namespace CardFactory
} // namespace forge
