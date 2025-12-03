#include <gtest/gtest.h>

#include <fstream>
#include <sstream>
#include <string>

#include "Parser/Parse.h"  // for sg::parseSpec
#include "Parser/Spec.h"   // for sg::GameSpec
#include "TestHelpers.h"

namespace parser {

class ParseTest : public BaseParseTest {
  protected:
    void SetUp() override {
        // `spec` loaded from BaseParseTest 
        loadAndParseGameFile("/workspaces/373-25-okroshka/games/rock-paper-scissors.game");
    }

    static const Value& getRequiredValue(const Map& valueMap, const std::string& key) {
        auto it = valueMap.find(key);
        if (it == valueMap.end()) {
            ADD_FAILURE() << "Missing key: " << key;
            throw std::runtime_error("Key not found: " + key);
        }
        return it->second;
    }

    static const Map& requireMap(const Value& value) {
        if (!value.isMap()) {
            ADD_FAILURE() << "Expected Map, got: " << value.getType();
            throw std::runtime_error("Type mismatch: expected Map");
        }
        return value.asMap();
    }

    static const List& requireList(const Value& value) {
        if (!value.isList()) {
            ADD_FAILURE() << "Expected List, got: " << value.getType();
            throw std::runtime_error("Type mismatch: expected List");
        }
        return value.asList();
    }
};

// === CONSTANTS SECTION ===
TEST_F(ParseTest, WeaponsParsed) {
    const List& weapons = requireList(getRequiredValue(spec.constants, "weapons"));
    ASSERT_EQ(weapons.size(), 3u) << "Expected 3 weapons defined";

    struct ExpectedWeapon { std::string name; std::string beats; };
    std::vector<ExpectedWeapon> expected = {
        {"Rock", "Scissors"},
        {"Paper", "Rock"},
        {"Scissors", "Paper"},
    };

    for (size_t i = 0; i < expected.size(); ++i) {
        const Map& weapon = requireMap(weapons[i]);
        EXPECT_EQ(getRequiredValue(weapon, "name").asString(), expected[i].name);
        EXPECT_EQ(getRequiredValue(weapon, "beats").asString(), expected[i].beats);
    }
}

// Verify winners variable is correctly initialized
TEST_F(ParseTest, WinnersVariableInitialization) {
    ASSERT_TRUE(spec.variables.contains("winners"));
    auto winners = spec.variables.at("winners").asList();

    EXPECT_TRUE(winners.empty());
    EXPECT_TRUE(spec.variables.at("winners").isList());
}

// Validate that all constants are properly parsed and of correct types
TEST_F(ParseTest, ConstantsStructureValidation) {
    ASSERT_TRUE(spec.constants.contains("weapons"));
    auto weapons = spec.constants.at("weapons").asList();

    // Ensure every weapon has required fields and types
    for (auto &w : weapons) {
        auto weapon = w.asMap();
        ASSERT_TRUE(weapon.contains("name"));
        ASSERT_TRUE(weapon.contains("beats"));

        EXPECT_TRUE(weapon.at("name").isString());
        EXPECT_TRUE(weapon.at("beats").isString());

        auto name = weapon.at("name").asString();
        auto beats = weapon.at("beats").asString();

        EXPECT_FALSE(name.empty());
        EXPECT_FALSE(beats.empty());
    }
}

// Ensure weapon relationships are consistent (no weapon beats itself)
TEST_F(ParseTest, WeaponsNoSelfBeat) {
    auto weapons = spec.constants.at("weapons").asList();
    for (auto &w : weapons) {
        auto weapon = w.asMap();
        auto name = weapon.at("name").asString();
        auto beats = weapon.at("beats").asString();
        EXPECT_NE(name, beats) << "Weapon '" << name << "' should not beat itself.";
    }
}

// Ensure all "beats" values refer to valid weapons
TEST_F(ParseTest, WeaponsBeatReferenceValid) {
    auto weapons = spec.constants.at("weapons").asList();

    std::set<std::string> weaponNames;
    for (auto &w : weapons) {
        weaponNames.insert(w.asMap().at("name").asString());
    }

    for (auto &w : weapons) {
        auto beats = w.asMap().at("beats").asString();
        EXPECT_TRUE(weaponNames.count(beats)) 
            << "Weapon beats invalid target: " << beats;
    }
}

// === VARIABLES SECTION ===
TEST_F(ParseTest, WinnersVariableParsed) {
    const Value& winnersValue = getRequiredValue(spec.variables, "winners");
    const List& winners = requireList(winnersValue);
    EXPECT_TRUE(winners.empty()) << "'winners' list should start empty";
}

// === PER-PLAYER SECTION ===
TEST_F(ParseTest, PerPlayerParsed) {
    ASSERT_TRUE(spec.perPlayer.contains("wins")) << "Missing per-player 'wins' variable";

    const Value& winsValue = spec.perPlayer.at("wins");
    EXPECT_TRUE(winsValue.isInt()) << "'wins' should be integer type";
    EXPECT_EQ(winsValue.asInt(), 0) << "'wins' should initialize to 0";
}

TEST_F(ParseTest, PerPlayerWinsStartsAtZero) {
    ASSERT_TRUE(spec.perPlayer.contains("wins"));
    auto wins = spec.perPlayer.at("wins");
    EXPECT_TRUE(wins.isInt());
    EXPECT_EQ(wins.asInt(), 0);
}

// === PER-AUDIENCE SECTION ===
TEST_F(ParseTest, PerAudienceParsed) {
    EXPECT_TRUE(spec.perAudience.empty()) << "Expected empty per-audience section";
}

// Ensure per-audience is indeed empty and no unrecognized keys exist
TEST_F(ParseTest, PerAudienceEmpty) {
    EXPECT_TRUE(spec.perAudience.empty())
        << "Per-audience section should start empty.";
}

// === CROSS-SECTION CONSISTENCY ===
TEST_F(ParseTest, ConstantsAndVariables) {
    const List& weapons = requireList(getRequiredValue(spec.constants, "weapons"));
    EXPECT_FALSE(weapons.empty()) << "'weapons' list should not be empty";

    const List& winners = requireList(getRequiredValue(spec.variables, "winners"));
    EXPECT_TRUE(winners.empty()) << "'winners' list should start empty";
}

// === TYPE CHECKS ===
TEST_F(ParseTest, PerPlayerTypeCheck) {
    ASSERT_TRUE(spec.perPlayer.contains("wins"));
    EXPECT_TRUE(spec.perPlayer.at("wins").isInt());
}

TEST_F(ParseTest, VariablesTypeCheck) {
    ASSERT_TRUE(spec.variables.contains("winners"));
    EXPECT_TRUE(spec.variables.at("winners").isList());
}

// === ROBUSTNESS / EDGE CASES ===
TEST_F(ParseTest, HandlesMissingKeysGracefully) {
    EXPECT_EQ(spec.constants.count("nonexistent"), 0);
    EXPECT_EQ(spec.variables.count("fake"), 0);
    EXPECT_EQ(spec.perPlayer.count("ghost"), 0);
}

TEST_F(ParseTest, WeaponsDataIntegrity) {
    const List& weapons = requireList(getRequiredValue(spec.constants, "weapons"));
    for (const auto& w : weapons) {
        const Map& weapon = requireMap(w);
        EXPECT_TRUE(weapon.contains("name")) << "Weapon missing 'name' key";
        EXPECT_TRUE(weapon.contains("beats")) << "Weapon missing 'beats' key";

        const std::string& name = getRequiredValue(weapon, "name").asString();
        const std::string& beats = getRequiredValue(weapon, "beats").asString();
        EXPECT_FALSE(name.empty());
        EXPECT_FALSE(beats.empty());
    }
}

// Ensure "spec" is internally consistent
TEST_F(ParseTest, SpecConsistency) {
    ASSERT_TRUE(spec.constants.contains("weapons"));
    ASSERT_TRUE(spec.variables.contains("winners"));
    ASSERT_TRUE(spec.perPlayer.contains("wins"));

    auto weapons = spec.constants.at("weapons").asList();
    auto wins = spec.perPlayer.at("wins");

    auto winnersValue = spec.variables.at("winners");
   
    EXPECT_TRUE(winnersValue.isList()); 
                   
    auto winnersList = winnersValue.asList();    
        
    EXPECT_TRUE(winnersList.empty());                  
    EXPECT_TRUE(wins.isInt());
    EXPECT_TRUE(!weapons.empty());
}

TEST_F(ParseTest, StructureSizes) {
    EXPECT_EQ(spec.constants.size(), 1) << "Should have exactly one constant section.";
    EXPECT_EQ(spec.variables.size(), 1) << "Should have exactly one variable section.";
    EXPECT_EQ(spec.perPlayer.size(), 1) << "Should have exactly one per-player section.";
    EXPECT_EQ(spec.perAudience.size(), 0) << "Per-audience section should be empty.";
}

TEST_F(ParseTest, SpecNoUnexpectedKeys) {
    for (const auto& [key, _] : spec.constants) {
        EXPECT_EQ(key, "weapons") << "Unexpected key in constants: " << key;
    }
    for (const auto& [key, _] : spec.variables) {
        EXPECT_EQ(key, "winners") << "Unexpected key in variables: " << key;
    }
    for (const auto& [key, _] : spec.perPlayer) {
        EXPECT_EQ(key, "wins") << "Unexpected key in per-player: " << key;
    }
    EXPECT_TRUE(spec.perAudience.empty()) << "Per-audience should have no keys.";
}

}  // namespace sg
