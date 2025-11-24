#include <gtest/gtest.h>
#include "RangeInput.h"
#include "GenericMessage.h"
#include <nlohmann/json.hpp>

using namespace networking;
using json = nlohmann::json;

class RangeInputTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

// Test constructor
TEST_F(RangeInputTest, ConstructWithValidData) {
    RangeInput msg(7);
    
    EXPECT_EQ(msg.getType(), MessageType::RANGE_INPUT);
    EXPECT_EQ(msg.getValue(), 7);
}

// Test transforming to JSON
TEST_F(RangeInputTest, ToJsonProducesValidJson) {
    RangeInput msg(42);
    std::string jsonStr = msg.toJson();
    
    json j = json::parse(jsonStr);
    EXPECT_EQ(j["type"].get<std::string>(), "RANGE_INPUT");
    EXPECT_EQ(j["value"].get<int>(), 42);
}

// Test constructing from JSON with string type
TEST_F(RangeInputTest, FromJsonWithStringFields) {
    json j;
    j["type"] = "RANGE_INPUT";
    j["value"] = 10;
    
    RangeInput msg = RangeInput::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::RANGE_INPUT);
    EXPECT_EQ(msg.getValue(), 10);
}

// Test constructing from JSON with integer type
TEST_F(RangeInputTest, FromJsonWithIntegerFields) {
    json j;
    j["type"] = static_cast<int>(MessageType::RANGE_INPUT);
    j["value"] = 5;
    
    RangeInput msg = RangeInput::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::RANGE_INPUT);
    EXPECT_EQ(msg.getValue(), 5);
}

// Test both constructing and transforming to/from JSON
TEST_F(RangeInputTest, RoundTripSerializationDeserialization) {
    RangeInput original(25);
    std::string jsonStr = original.toJson();
    RangeInput reconstructed = RangeInput::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getType(), original.getType());
    EXPECT_EQ(reconstructed.getValue(), original.getValue());
}

// Test missing type field
TEST_F(RangeInputTest, FromJsonMissingTypeThrows) {
    json j;
    j["value"] = 5;
    
    EXPECT_THROW({
        RangeInput::fromJson(j.dump());
    }, MessageParseException);
}

// Test missing value field
TEST_F(RangeInputTest, FromJsonMissingValueThrows) {
    json j;
    j["type"] = "RANGE_INPUT";
    
    EXPECT_THROW({
        RangeInput::fromJson(j.dump());
    }, MessageParseException);
}

// Test value field wrong type
TEST_F(RangeInputTest, FromJsonValueNotIntThrows) {
    json j;
    j["type"] = "RANGE_INPUT";
    j["value"] = "ten";
    
    EXPECT_THROW({
        RangeInput::fromJson(j.dump());
    }, MessageParseException);
}

// Test integration with GenericMessage
TEST_F(RangeInputTest, ConversionFromGenericMessage) {
    json j;
    j["type"] = "RANGE_INPUT";
    j["value"] = 99;
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    EXPECT_EQ(generic.getType(), MessageType::RANGE_INPUT);
    
    RangeInput msg = generic.toRangeInput();
    EXPECT_EQ(msg.getValue(), 99);
}
