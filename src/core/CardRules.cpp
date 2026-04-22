#include "core/CardRules.h"
#include "util/TextUtil.h"
#include "util/FileSection.h"
#include "util/FileSection.h"
#include <fstream>
#include <sstream>
#include <algorithm>

namespace forge {

CardRules CardRules::parseFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return CardRules();
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return parseFromString(buffer.str());
}

CardRules CardRules::parseFromString(const std::string& content) {
    CardRules rules;
    rules.parseContent(content);
    return rules;
}

void CardRules::parseContent(const std::string& content) {
    std::istringstream stream(content);
    std::string line;

    while (std::getline(stream, line)) {
        // Remove trailing \r
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        // Trim
        line = TextUtil::trim(line);

        // Skip empty lines and comments
        if (line.empty() || line[0] == '#' || line[0] == ';') continue;

        // Split key:value at first ':'
        std::string key, value;
        TextUtil::splitKeyValue(line, ':', key, value);

        if (key.empty()) continue;

        parseLine(key, value);
    }
}

void CardRules::parseLine(const std::string& key, const std::string& value) {
    char firstChar = key[0];

    switch (firstChar) {
        case 'A': {
            if (TextUtil::equalsIgnoreCase(key, "A")) {
                // Ability line: A:SP$ Draw | NumCards$ 3
                if (currentFaceIndex_ < faces_.size()) {
                    faces_[currentFaceIndex_].addAbility(value);
                }
            } else if (TextUtil::startsWithIgnoreCase(key, "AlternateMode")) {
                splitType_ = parseSplitType(value);
                // Ensure we have a second face
                if (faces_.size() < 2) {
                    faces_.resize(2);
                }
            } else if (TextUtil::equalsIgnoreCase(key, "ALTERNATE")) {
                // ALTERNATE: switch to next face
                currentFaceIndex_++;
                if (currentFaceIndex_ >= faces_.size()) {
                    faces_.resize(currentFaceIndex_ + 1);
                }
            } else if (TextUtil::startsWithIgnoreCase(key, "Artist")) {
                faces_[currentFaceIndex_ < faces_.size() ? currentFaceIndex_ : 0].setArtist(value);
            }
            break;
        }

        case 'C': {
            if (TextUtil::startsWithIgnoreCase(key, "Colors")) {
                // Explicit color assignment (used for transform backs)
                ColorSet cs(value);
                faces_[currentFaceIndex_ < faces_.size() ? currentFaceIndex_ : 0].setColor(cs);
                faces_[currentFaceIndex_ < faces_.size() ? currentFaceIndex_ : 0].setHasExplicitColor(true);
            }
            break;
        }

        case 'D': {
            if (TextUtil::startsWithIgnoreCase(key, "DeckNeeds")) {
                deckNeeds_ = value;
            } else if (TextUtil::startsWithIgnoreCase(key, "DeckHas")) {
                deckHas_ = value;
            } else if (TextUtil::startsWithIgnoreCase(key, "Draft")) {
                if (currentFaceIndex_ < faces_.size()) {
                    faces_[currentFaceIndex_].addDraftAction(value);
                }
            } else if (TextUtil::startsWithIgnoreCase(key, "Defense")) {
                faces_[currentFaceIndex_ < faces_.size() ? currentFaceIndex_ : 0].setDefense(value);
            }
            break;
        }

        case 'F': {
            if (TextUtil::startsWithIgnoreCase(key, "FlavorName")) {
                faces_[currentFaceIndex_ < faces_.size() ? currentFaceIndex_ : 0].setFlavorName(value);
            }
            break;
        }

        case 'H': {
            if (TextUtil::startsWithIgnoreCase(key, "HandLifeModifier")) {
                // Format: "Hand:Life" e.g., "2:-2"
                auto parts = TextUtil::split(value, ':');
                if (parts.size() >= 2) {
                    deltaHand_ = TextUtil::parseInt(parts[0]);
                    deltaLife_ = TextUtil::parseInt(parts[1]);
                }
            }
            break;
        }

        case 'K': {
            if (TextUtil::equalsIgnoreCase(key, "K")) {
                // Keyword line: K:Flying, First Strike
                auto keywords = TextUtil::split(value, ',');
                for (auto& kw : keywords) {
                    kw = TextUtil::trim(kw);
                    if (!kw.empty()) {
                        faces_[currentFaceIndex_ < faces_.size() ? currentFaceIndex_ : 0].addKeyword(kw);
                    }
                }
            }
            break;
        }

        case 'L': {
            if (TextUtil::startsWithIgnoreCase(key, "Lights")) {
                faces_[currentFaceIndex_ < faces_.size() ? currentFaceIndex_ : 0].setAttractionLights(TextUtil::parseInt(value));
            }
            else if (TextUtil::startsWithIgnoreCase(key, "Loyalty")) {
                faces_[currentFaceIndex_ < faces_.size() ? currentFaceIndex_ : 0].setInitialLoyalty(value);
            }
            break;
        }

        case 'M': {
            if (TextUtil::startsWithIgnoreCase(key, "ManaCost")) {
                ManaCost mc = ManaCost::parse(value);
                faces_[currentFaceIndex_ < faces_.size() ? currentFaceIndex_ : 0].setManaCost(mc);
            } else if (TextUtil::startsWithIgnoreCase(key, "MeldPair")) {
                meldWith_ = value;
            }
            break;
        }

        case 'N': {
            if (TextUtil::startsWithIgnoreCase(key, "Name")) {
                if (currentFaceIndex_ >= faces_.size()) {
                    faces_.resize(currentFaceIndex_ + 1);
                }
                faces_[currentFaceIndex_].setName(value);
            }
            break;
        }

        case 'O': {
            if (TextUtil::startsWithIgnoreCase(key, "Oracle")) {
                faces_[currentFaceIndex_ < faces_.size() ? currentFaceIndex_ : 0].setOracleText(value);
            }
            break;
        }

        case 'P': {
            if (TextUtil::startsWithIgnoreCase(key, "PT")) {
                // Power/Toughness: "2/2" or "+2/+2"
                auto parts = TextUtil::split(value, '/');
                if (parts.size() >= 2) {
                    faces_[currentFaceIndex_ < faces_.size() ? currentFaceIndex_ : 0].setPower(TextUtil::trim(parts[0]));
                    faces_[currentFaceIndex_ < faces_.size() ? currentFaceIndex_ : 0].setToughness(TextUtil::trim(parts[1]));
                }
            }
            break;
        }

        case 'R': {
            if (TextUtil::equalsIgnoreCase(key, "R")) {
                // Replacement effect line
                if (currentFaceIndex_ < faces_.size()) {
                    faces_[currentFaceIndex_].addReplacement(value);
                }
            } else if (TextUtil::startsWithIgnoreCase(key, "Rarity")) {
                std::string trimmed = TextUtil::trim(value);
                if (!trimmed.empty()) {
                    rarity_ = parseRarity(trimmed[0]);
                }
            }
            break;
        }

        case 'S': {
            if (TextUtil::startsWithIgnoreCase(key, "SVar")) {
                // Script variable: SVar:Name:Value (note: extra colon!)
                // The format is "SVar:X:Count$Creatures"
                // After first split on ':', key="SVar", value="X:Count$Creatures"
                size_t colonPos = value.find(':');
                if (colonPos != std::string::npos) {
                    std::string svarName = TextUtil::trim(value.substr(0, colonPos));
                    std::string svarValue = TextUtil::trim(value.substr(colonPos + 1));
                    if (currentFaceIndex_ < faces_.size()) {
                        faces_[currentFaceIndex_].setSVar(svarName, svarValue);
                    }
                }
            } else if (TextUtil::equalsIgnoreCase(key, "S")) {
                // Static ability line
                if (currentFaceIndex_ < faces_.size()) {
                    faces_[currentFaceIndex_].addStaticAbility(value);
                }
            } else if (TextUtil::startsWithIgnoreCase(key, "SPECIALIZE")) {
                // Specialize face switch: SPECIALIZE:W
                ColorSet cs(value);
                int colorIndex = 0;
                if (cs.hasWhite())   colorIndex = 1;
                else if (cs.hasBlue())   colorIndex = 2;
                else if (cs.hasBlack())  colorIndex = 3;
                else if (cs.hasRed())    colorIndex = 4;
                else if (cs.hasGreen())  colorIndex = 5;

                currentFaceIndex_ = 1 + colorIndex;
                if (currentFaceIndex_ >= faces_.size()) {
                    faces_.resize(currentFaceIndex_ + 1);
                }
            } else if (TextUtil::startsWithIgnoreCase(key, "SetCode")) {
                setCode_ = value;
            }
            break;
        }

        case 'T': {
            if (TextUtil::equalsIgnoreCase(key, "T")) {
                // Trigger line
                if (currentFaceIndex_ < faces_.size()) {
                    faces_[currentFaceIndex_].addTrigger(value);
                }
            } else if (TextUtil::startsWithIgnoreCase(key, "Types")) {
                CardType ct(value);
                faces_[currentFaceIndex_ < faces_.size() ? currentFaceIndex_ : 0].setType(ct);
            } else if (TextUtil::startsWithIgnoreCase(key, "Text")) {
                if (currentFaceIndex_ < faces_.size()) {
                    faces_[currentFaceIndex_].addNonAbilityText(value);
                }
            }
            break;
        }

        case 'V': {
            if (TextUtil::startsWithIgnoreCase(key, "Variant")) {
                // Functional variant: Variant:LightName
                // Subsequent lines until next Variant or face change go into this variant
                // For simplicity, we store the variant name
            }
            break;
        }

        default: {
            // AI hints
            if (TextUtil::equalsIgnoreCase(key, "AI")) {
                // AI hint: AI:RemoveDeck or AI value
                // The key is just "AI", but original line was "AI:RemoveDeck:value" or similar
                // Since we only split at first ':', value here is "RemoveDeck:value"
                if (TextUtil::equalsIgnoreCase(value, "AI") || TextUtil::equalsIgnoreCase(value, "true")) {
                    removedFromAiDecks_ = true;
                } else if (TextUtil::equalsIgnoreCase(value, "Random")) {
                    removedFromRandomDecks_ = true;
                } else if (TextUtil::equalsIgnoreCase(value, "NonCommander")) {
                    removedFromAiDecks_ = true;
                    removedFromRandomDecks_ = true;
                } else {
                    removedFromAiDecks_ = true;
                }
            } else if (TextUtil::startsWithIgnoreCase(key, "DeckHints")) {
                // DeckHints: Needs type|Has type
                auto parts = TextUtil::split(value, '|');
                for (auto& p : parts) {
                    p = TextUtil::trim(p);
                    if (TextUtil::startsWithIgnoreCase(p, "Needs")) {
                        deckNeeds_ = p.substr(5);
                    } else if (TextUtil::startsWithIgnoreCase(p, "Has")) {
                        deckHas_ = p.substr(3);
                    }
                }
            }
            break;
        }
    }
}

// ============================================================================
// Color Identity (CR 903.4)
// ============================================================================

ColorSet CardRules::getColorIdentity() const {
    uint8_t mask = 0;

    for (const auto& face : faces_) {
        // 1. Mana cost colors
        mask |= face.getManaCost().getColorProfile().mask();

        // 2. Color indicator (explicit color on back face)
        if (face.hasExplicitColor()) {
            mask |= face.getColor().mask();
        }

        // 3. Any colored mana symbols in rules text (SVar values, ability text, etc.)
        // Scan abilities, triggers, SVar values, static abilities, replacements
        auto scanForColors = [&mask](const std::vector<std::string>& texts) {
            for (const auto& text : texts) {
                for (char c : text) {
                    switch (c) {
                        case 'W': mask |= Color::WHITE; break;
                        case 'U': mask |= Color::BLUE; break;
                        case 'B': mask |= Color::BLACK; break;
                        case 'R': mask |= Color::RED; break;
                        case 'G': mask |= Color::GREEN; break;
                    }
                }
            }
        };

        scanForColors(face.getAbilities());
        scanForColors(face.getTriggers());
        scanForColors(face.getStaticAbilities());
        scanForColors(face.getReplacements());
        scanForColors(face.getDraftActions());

        // Also scan SVar values
        for (const auto& [name, val] : face.getSVars()) {
            for (char c : val) {
                switch (c) {
                    case 'W': mask |= Color::WHITE; break;
                    case 'U': mask |= Color::BLUE; break;
                    case 'B': mask |= Color::BLACK; break;
                    case 'R': mask |= Color::RED; break;
                    case 'G': mask |= Color::GREEN; break;
                }
            }
        }
    }

    // Remove colorless from identity
    mask &= Color::ALL_COLORS;
    return ColorSet(mask);
}

ColorSet CardRules::getColor() const {
    uint8_t mask = 0;
    for (const auto& face : faces_) {
        if (face.hasExplicitColor()) {
            mask |= face.getColor().mask();
        } else {
            mask |= face.getManaCost().getColorProfile().mask();
        }
    }
    return ColorSet(mask);
}

std::string CardRules::getDisplayName() const {
    if (!faces_[0].getFlavorName().empty()) {
        return faces_[0].getFlavorName();
    }
    return faces_[0].getName();
}

bool CardRules::canBeCommander() const {
    // Legendary creatures can always be commanders
    if (getType().isLegendary() && getType().isCreature()) return true;
    // Planeswalker redirect rule (since 2020)
    if (getType().isLegendary() && getType().isPlaneswalker()) return true;
    // Cards that explicitly say they can be your commander
    for (const auto& face : faces_) {
        for (const auto& ab : face.getAbilities()) {
            if (TextUtil::containsIgnoreCase(ab, "can be your commander")) return true;
        }
    }
    return false;
}

bool CardRules::canBeOathbreaker() const {
    // Planeswalkers can be oathbreakers
    if (getType().isPlaneswalker()) return true;
    // Instant/sorcery can be signature spells
    if (getType().isInstant() || getType().isSorcery()) return true;
    return false;
}

CardFace& CardRules::getSpecializeFace(int index) {
    int faceIdx = 1 + index; // Specialize faces start at index 1+colorIndex
    return faces_[faceIdx];
}

const CardFace& CardRules::getSpecializeFace(int index) const {
    int faceIdx = 1 + index;
    return faces_[faceIdx];
}

std::string CardRules::toString() const {
    std::string result;
    result += "Name: " + getName() + "\n";
    if (isMultiFaced()) {
        result += "Faces: " + std::to_string(faces_.size()) + "\n";
    }
    result += "ManaCost: " + getManaCost().toString() + "\n";
    result += "Type: " + getType().toString() + "\n";
    result += "ColorIdentity: " + getColorIdentity().toString() + "\n";
    result += "SplitType: " + splitTypeToString(splitType_) + "\n";
    if (getMainPart().hasPT()) {
        result += "PT: " + getMainPart().getPower() + "/" + getMainPart().getToughness() + "\n";
    }
    if (getMainPart().hasLoyalty()) {
        result += "Loyalty: " + getMainPart().getInitialLoyalty() + "\n";
    }
    for (size_t i = 0; i < faces_.size(); i++) {
        if (!faces_[i].getKeywords().empty()) {
            result += "Face " + std::to_string(i) + " Keywords: ";
            for (const auto& kw : faces_[i].getKeywords()) {
                result += kw + ", ";
            }
            result += "\n";
        }
        if (!faces_[i].getAbilities().empty()) {
            result += "Face " + std::to_string(i) + " Abilities (" +
                     std::to_string(faces_[i].getAbilities().size()) + ")\n";
        }
        if (!faces_[i].getTriggers().empty()) {
            result += "Face " + std::to_string(i) + " Triggers (" +
                     std::to_string(faces_[i].getTriggers().size()) + ")\n";
        }
        if (!faces_[i].getSVars().empty()) {
            result += "Face " + std::to_string(i) + " SVars (" +
                     std::to_string(faces_[i].getSVars().size()) + ")\n";
        }
    }
    return result;
}

} // namespace forge
