#include <gtest/gtest.h>

#include <fstream>
#include <sstream>
#include <string>

#include "Parse.h"  // for sg::parseSpec
#include "Spec.h"   // for sg::GameSpec

#include "TestHelpers.h"


namespace sg {

class ParseTest : public BaseParseTest  {
  protected:

    void SetUp() override {
        // `spec` loaded from BaseParseTest
        loadAndParseGameFile("/workspaces/373-25-okroshka/games/rock-paper-scissors.game");
    }

    static const Value& getRequiredValue(const Map& valueMap, const std::string& key) {
        auto it = valueMap.find(key);
        if (it == valueMap.end()) {
            ADD_FAILURE() << "Missing key in map: " << key;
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

    static std::pair<int64_t, int64_t> parseRangePair(const Value& rangeValue) {
        const auto& rangeList = requireList(rangeValue);
        if (rangeList.size() != 2 || !rangeList[0].isInt() || !rangeList[1].isInt()) {
            ADD_FAILURE() << "Range must contain exactly two integer elements.";
            throw std::runtime_error("Invalid range format");
        }
        return {rangeList[0].asInt(), rangeList[1].asInt()};
    }

};

// Test constants section
TEST_F(ParseTest, WeaponsParsed) {
    sg::List weapons = spec.constants.at("weapons").asList();
    EXPECT_EQ(weapons.size(), 3);

    sg::Map rock = weapons[0].asMap();
    EXPECT_EQ(rock.at("name").asString(), "Rock");
    EXPECT_EQ(rock.at("beats").asString(), "Scissors");

    sg::Map paper = weapons[1].asMap();
    EXPECT_EQ(paper.at("name").asString(), "Paper");
    EXPECT_EQ(paper.at("beats").asString(), "Rock");

    sg::Map scissors = weapons[2].asMap();
    EXPECT_EQ(scissors.at("name").asString(), "Scissors");
    EXPECT_EQ(scissors.at("beats").asString(), "Paper");
}

// Test winner variables section
TEST_F(ParseTest, WinnersVariableParsed) {
    EXPECT_TRUE(spec.variables.contains("winners"));
    EXPECT_TRUE(spec.variables.at("winners").asList().empty());
}

// Test per-player section
TEST_F(ParseTest, PerPlayerParsed) {
    ASSERT_TRUE(spec.perPlayer.contains("wins"));
}

// Test per-audience section
TEST_F(ParseTest, PerAudienceParsed) {
    EXPECT_TRUE(spec.perAudience.empty());
}


TEST_F(ParseTest, ConstantsAndVariables) {
    ASSERT_TRUE(spec.constants.contains("weapons"));
    EXPECT_TRUE(!spec.constants["weapons"].asList().empty());

    ASSERT_TRUE(spec.variables.contains("winners"));
    EXPECT_TRUE(spec.variables["winners"].asList().empty());
}

// Type Checks

TEST_F(ParseTest, PerPlayerTypeCheck) {
    auto wins = spec.perPlayer.at("wins");
    EXPECT_TRUE(wins.isInt());
}

TEST_F(ParseTest, VariablesTypeCheck) {
    auto winners = spec.variables.at("winners");
    EXPECT_TRUE(winners.isList());
}

// ============================================================================
// Constants
// ============================================================================

// ============================================================================
// Variables
// ============================================================================

// ============================================================================
// Per-Player Variables
// ============================================================================


// Maybe invalid data checks can be added?

}  // namespace sg
