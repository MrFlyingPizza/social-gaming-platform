#include <gtest/gtest.h>

#include <fstream>
#include <sstream>
#include <string>

#include "Parse.h"  // for sg::parseSpec
#include "Spec.h"   // for sg::GameSpec
#include "TestHelpers.h"


namespace sg {

class ParseConfigTest : public BaseParseTest  {
  protected:

    void SetUp() override {
        // `spec` loaded from BaseParseTest
        loadAndParseGameFile("/workspaces/373-25-okroshka/games/rock-paper-scissors.game");
    }
    
};

// Test constants section
TEST_F(ParseConfigTest, WeaponsParsed) {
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
TEST_F(ParseConfigTest, WinnersVariableParsed) {
    EXPECT_TRUE(spec.variables.contains("winners"));
    EXPECT_TRUE(spec.variables.at("winners").asList().empty());
}

// Test per-player section
TEST_F(ParseConfigTest, PerPlayerParsed) {
    ASSERT_TRUE(spec.perPlayer.contains("wins"));
}

// Test per-audience section
TEST_F(ParseConfigTest, PerAudienceParsed) {
    EXPECT_TRUE(spec.perAudience.empty());
}

TEST_F(ParseConfigTest, ConstantsAndVariables) {
    ASSERT_TRUE(spec.constants.contains("weapons"));
    EXPECT_TRUE(!spec.constants["weapons"].asList().empty());

    ASSERT_TRUE(spec.variables.contains("winners"));
    EXPECT_TRUE(spec.variables["winners"].asList().empty());
}

// Type Checks

TEST_F(ParseConfigTest, PerPlayerTypeCheck) {
    auto wins = spec.perPlayer.at("wins");
    EXPECT_TRUE(wins.isInt());
}

TEST_F(ParseConfigTest, VariablesTypeCheck) {
    auto winners = spec.variables.at("winners");
    EXPECT_TRUE(winners.isList());
}

// TODO: Test rules section
TEST_F(ParseConfigTest, RulesParsed) {
    // Nothing for now
}

// Maybe invalid data checks can be added?

}  // namespace sg
