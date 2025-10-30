#include <cpp-tree-sitter.h> 
#include <gtest/gtest.h>

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Parse.h"  // for sg::Parser / sg::parseSpec
#include "Spec.h"   // for sg::GameSpec, sg::Value, sg::Map, sg::List
#include "TestHelpers.h"

namespace sg {

class ParseConfigTest : public BaseParseTest {
  protected:

    void SetUp() override {
        // `spec` loaded from BaseParseTest 
        loadAndParseGameFile("/workspaces/373-25-okroshka/games/test/config-coverage.game");
    }

    /**
     * @brief Safely retrieves a key from a Value::Map.
     * @param valueMap The map to query.
     * @param key The key name to search for.
     * @return const Value& associated with key.
     * @throws std::runtime_error if key does not exist.
     *
     * Avoids unsafe lookups and provides detailed failure messages.
     */
    static const Value& getRequiredValue(const Map& valueMap, const std::string& key) {
        auto iterator = valueMap.find(key);
        if (iterator == valueMap.end()) {
            ADD_FAILURE() << "Missing key in map: " << key;
            throw std::runtime_error("Key not found: " + key);
        }
        return iterator->second;
    }

    /**
     * @brief Asserts a Value is a Map and returns it.
     * @param value The Value to check.
     * @return const Map& reference.
     * @throws std::runtime_error if not a map.
     */
    static const Map& requireMap(const Value& value) {
        if (!value.isMap()) {
            ADD_FAILURE() << "Expected Map, got: " << value.getType();
            throw std::runtime_error("Type mismatch: expected Map");
        }
        return value.asMap();
    }

    /**
     * @brief Asserts a Value is a List and returns it.
     * @param value The Value to check.
     * @return const List& reference.
     * @throws std::runtime_error if not a list.
     */
    static const List& requireList(const Value& value) {
        if (!value.isList()) {
            ADD_FAILURE() << "Expected List, got: " << value.getType();
            throw std::runtime_error("Type mismatch: expected List");
        }
        return value.asList();
    }

    /**
     * @brief Extracts a two-integer list `[min, max]` as a std::pair.
     * @param rangeValue The Value expected to hold a two-element list.
     * @return std::pair<int64_t, int64_t> representing the numeric range.
     * @throws std::runtime_error if invalid shape or types.
     */
    static std::pair<int64_t, int64_t> parseRangePair(const Value& rangeValue) {
        const auto& rangeList = requireList(rangeValue);
        if (rangeList.size() != 2 || !rangeList[0].isInt() || !rangeList[1].isInt()) {
            ADD_FAILURE() << "Range must contain exactly two integer elements.";
            throw std::runtime_error("Invalid range format");
        }
        return {rangeList[0].asInt(), rangeList[1].asInt()};
    }

    /**
     * @brief Retrieves a setup configuration definition by key.
     * @param setupKey The setup identifier (e.g. "max_rounds").
     * @return const Map& for the setup definition.
     * @throws std::runtime_error if the key is missing or value type is not Map.
     */
    const Map& getSetupDefinition(const std::string& setupKey) {
        const Value& setupValue = getRequiredValue(spec.config.setup, setupKey);
        return requireMap(setupValue);
    }
};

//
// ─── TEST CASES ──────────────────────────────────────────────────────────────
//

// === Top-Level Configuration ===
TEST_F(ParseConfigTest, TopLevelConfigurationParsedCorrectly) {
    EXPECT_EQ(spec.config.name, "Config Coverage: All Setup Kinds");

    EXPECT_EQ(spec.config.playerRange.first, 1);
    EXPECT_EQ(spec.config.playerRange.second, 16);

    EXPECT_TRUE(spec.config.audience);

    const std::vector<std::string> expectedSetupKeys = {
        "allow_powerups",  "max_rounds",        "min_players_needed",
        "welcome_message", "team_name_prefix",  "game_mode",
        "map_rotation",    "security_question", "advanced_settings"};

    for (const std::string& key : expectedSetupKeys) {
        EXPECT_NE(spec.config.setup.find(key), spec.config.setup.end())
            << "Expected setup entry missing: " << key;
    }
}

// === BOOLEAN - with default ===
TEST_F(ParseConfigTest, BooleanSetupParsesCorrectly) {
    const auto& setupDefinition = getSetupDefinition("allow_powerups");

    EXPECT_EQ(getRequiredValue(setupDefinition, "kind").asString(), "boolean");
    EXPECT_EQ(getRequiredValue(setupDefinition, "prompt").asString(), "Enable power-ups?");
    EXPECT_TRUE(getRequiredValue(setupDefinition, "default").asBool());
}

// === INTEGER - with range + default ===
TEST_F(ParseConfigTest, IntegerSetupWithDefaultParsesCorrectly) {
    const auto& setupDefinition = getSetupDefinition("max_rounds");

    EXPECT_EQ(getRequiredValue(setupDefinition, "kind").asString(), "integer");
    EXPECT_EQ(getRequiredValue(setupDefinition, "prompt").asString(), "Maximum number of rounds");

    auto [minValue, maxValue] = parseRangePair(getRequiredValue(setupDefinition, "range"));
    EXPECT_EQ(minValue, 1);
    EXPECT_EQ(maxValue, 50);

    EXPECT_EQ(getRequiredValue(setupDefinition, "default").asInt(), 10);
}

// === INTEGER - with range only ===
TEST_F(ParseConfigTest, IntegerSetupWithRangeOnlyParsesCorrectly) {
    const auto& setupDefinition = getSetupDefinition("min_players_needed");

    EXPECT_EQ(getRequiredValue(setupDefinition, "kind").asString(), "integer");
    EXPECT_EQ(getRequiredValue(setupDefinition, "prompt").asString(),
              "Minimum players required to start");

    auto [minValue, maxValue] = parseRangePair(getRequiredValue(setupDefinition, "range"));
    EXPECT_EQ(minValue, 1);
    EXPECT_EQ(maxValue, 16);

    EXPECT_EQ(setupDefinition.count("default"), 0u);
}

// === STRING - with default ===
TEST_F(ParseConfigTest, StringSetupWithDefaultParsesCorrectly) {
    const auto& setupDefinition = getSetupDefinition("welcome_message");

    EXPECT_EQ(getRequiredValue(setupDefinition, "kind").asString(), "string");
    EXPECT_EQ(getRequiredValue(setupDefinition, "prompt").asString(), "Welcome message to display");
    EXPECT_EQ(getRequiredValue(setupDefinition, "default").asString(), "Welcome to the arena!");
}

// === STRING - no default ===
TEST_F(ParseConfigTest, StringSetupWithoutDefaultParsesCorrectly) {
    const auto& setupDefinition = getSetupDefinition("team_name_prefix");

    EXPECT_EQ(getRequiredValue(setupDefinition, "kind").asString(), "string");
    EXPECT_EQ(getRequiredValue(setupDefinition, "prompt").asString(), "Prefix for team names");
    EXPECT_EQ(setupDefinition.count("default"), 0u);
}

// === ENUM - with choices + default ===
TEST_F(ParseConfigTest, EnumSetupParsesCorrectly) {
    const auto& setupDefinition = getSetupDefinition("game_mode");

    EXPECT_EQ(getRequiredValue(setupDefinition, "kind").asString(), "enum");
    EXPECT_EQ(getRequiredValue(setupDefinition, "prompt").asString(), "Select a game mode");

    const auto& choicesMap = requireMap(getRequiredValue(setupDefinition, "choices"));
    EXPECT_EQ(getRequiredValue(choicesMap, "quick").asString(), "Short and punchy");
    EXPECT_EQ(getRequiredValue(choicesMap, "standard").asString(), "Balanced default");
    EXPECT_EQ(getRequiredValue(choicesMap, "marathon").asString(), "Long strategic session");

    EXPECT_EQ(getRequiredValue(setupDefinition, "default").asString(), "standard");
}

// === MULTIPLE-CHOICE - with choices + list default ===
TEST_F(ParseConfigTest, MultipleChoiceSetupParsesCorrectly) {
    const auto& setupDefinition = getSetupDefinition("map_rotation");

    EXPECT_EQ(getRequiredValue(setupDefinition, "kind").asString(), "multiple-choice");
    EXPECT_EQ(getRequiredValue(setupDefinition, "prompt").asString(),
              "Choose which maps to include");

    const auto& choicesMap = requireMap(getRequiredValue(setupDefinition, "choices"));
    EXPECT_EQ(getRequiredValue(choicesMap, "forest").asString(), "Forest Glade");
    EXPECT_EQ(getRequiredValue(choicesMap, "desert").asString(), "Desert Ruins");
    EXPECT_EQ(getRequiredValue(choicesMap, "tundra").asString(), "Frozen Tundra");
    EXPECT_EQ(getRequiredValue(choicesMap, "volcano").asString(), "Molten Core");

    const auto& defaultList = requireList(getRequiredValue(setupDefinition, "default"));
    ASSERT_EQ(defaultList.size(), 2u);
    EXPECT_EQ(defaultList[0].asString(), "forest");
    EXPECT_EQ(defaultList[1].asString(), "tundra");
}

// === QUESTION-ANSWER - string default ===
TEST_F(ParseConfigTest, QuestionAnswerSetupParsesCorrectly) {
    const auto& setupDefinition = getSetupDefinition("security_question");

    EXPECT_EQ(getRequiredValue(setupDefinition, "kind").asString(), "question-answer");
    EXPECT_EQ(getRequiredValue(setupDefinition, "prompt").asString(),
              "Set a security question for tiebreakers");
    EXPECT_EQ(getRequiredValue(setupDefinition, "default").asString(),
              "What is your favorite co-op move?");
}

// === JSON - object-shaped default ===
TEST_F(ParseConfigTest, JsonSetupParsesCorrectly) {
    const auto& setupDefinition = getSetupDefinition("advanced_settings");

    EXPECT_EQ(getRequiredValue(setupDefinition, "kind").asString(), "json");
    EXPECT_EQ(getRequiredValue(setupDefinition, "prompt").asString(),
              "Advanced JSON-like settings");

    const auto& defaultJsonMap = requireMap(getRequiredValue(setupDefinition, "default"));

    // primitive members
    EXPECT_TRUE(getRequiredValue(defaultJsonMap, "allowSkips").asBool());
    EXPECT_EQ(getRequiredValue(defaultJsonMap, "maxSkips").asInt(), 2);

    // nested map
    const auto& timeoutsMap = requireMap(getRequiredValue(defaultJsonMap, "timeouts"));
    EXPECT_EQ(getRequiredValue(timeoutsMap, "turnSeconds").asInt(), 30);
    EXPECT_EQ(getRequiredValue(timeoutsMap, "roundSeconds").asInt(), 300);

    // list
    const auto& tagsList = requireList(getRequiredValue(defaultJsonMap, "tags"));
    ASSERT_EQ(tagsList.size(), 2u);
    EXPECT_EQ(tagsList[0].asString(), "beta");
    EXPECT_EQ(tagsList[1].asString(), "fun");
}

}  // namespace sg
