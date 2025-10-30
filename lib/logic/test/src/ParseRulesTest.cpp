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
        loadAndParseGameFile("/workspaces/373-25-okroshka/games/rock-paper-scissors.game");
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