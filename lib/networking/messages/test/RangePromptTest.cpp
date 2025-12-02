#include <gtest/gtest.h>
#include "RangePrompt.h"
#include "GenericMessage.h"
#include <nlohmann/json.hpp>

using namespace networking;
using json = nlohmann::json;

class RangePromptTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

// Test constructor with timeout
TEST_F(RangePromptTest, ConstructWithValidDataAndTimeout) {
    RangePrompt msg("Select a number:", 1, 10, 30);
    
    EXPECT_EQ(msg.getType(), MessageType::RANGE_PROMPT);
    EXPECT_EQ(msg.getPrompt(), "Select a number:");
    EXPECT_EQ(msg.getMin(), 1);
    EXPECT_EQ(msg.getMax(), 10);
    EXPECT_EQ(msg.getTimeout(), 30);
}

// Test constructor without timeout
TEST_F(RangePromptTest, ConstructWithValidDataNoTimeout) {
    RangePrompt msg("Pick a value:", 0, 100);
    
    EXPECT_EQ(msg.getType(), MessageType::RANGE_PROMPT);
    EXPECT_EQ(msg.getPrompt(), "Pick a value:");
    EXPECT_EQ(msg.getMin(), 0);
    EXPECT_EQ(msg.getMax(), 100);
    EXPECT_EQ(msg.getTimeout(), -1);
}

// Test transforming to JSON with timeout
TEST_F(RangePromptTest, ToJsonProducesValidJsonWithTimeout) {
    RangePrompt msg("Choose:", 5, 15, 20);
    std::string jsonStr = msg.toJson();
    
    json j = json::parse(jsonStr);
    EXPECT_EQ(j["type"].get<std::string>(), "RANGE_PROMPT");
    EXPECT_EQ(j["prompt"].get<std::string>(), "Choose:");
    EXPECT_EQ(j["min"].get<int>(), 5);
    EXPECT_EQ(j["max"].get<int>(), 15);
    EXPECT_EQ(j["timeout"].get<int>(), 20);
}

// Test transforming to JSON without timeout
TEST_F(RangePromptTest, ToJsonProducesValidJsonWithoutTimeout) {
    RangePrompt msg("Enter value:", 1, 50);
    std::string jsonStr = msg.toJson();
    
    json j = json::parse(jsonStr);
    EXPECT_EQ(j["type"].get<std::string>(), "RANGE_PROMPT");
    EXPECT_EQ(j["prompt"].get<std::string>(), "Enter value:");
    EXPECT_EQ(j["min"].get<int>(), 1);
    EXPECT_EQ(j["max"].get<int>(), 50);
    EXPECT_FALSE(j.contains("timeout"));
}

// Test constructing from JSON with string type and timeout
TEST_F(RangePromptTest, FromJsonWithStringFieldsAndTimeout) {
    json j;
    j["type"] = "RANGE_PROMPT";
    j["prompt"] = "Pick a number:";
    j["min"] = 1;
    j["max"] = 100;
    j["timeout"] = 45;
    
    RangePrompt msg = RangePrompt::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::RANGE_PROMPT);
    EXPECT_EQ(msg.getPrompt(), "Pick a number:");
    EXPECT_EQ(msg.getMin(), 1);
    EXPECT_EQ(msg.getMax(), 100);
    EXPECT_EQ(msg.getTimeout(), 45);
}

// Test constructing from JSON with string type without timeout
TEST_F(RangePromptTest, FromJsonWithStringFieldsNoTimeout) {
    json j;
    j["type"] = "RANGE_PROMPT";
    j["prompt"] = "Select:";
    j["min"] = 10;
    j["max"] = 20;
    
    RangePrompt msg = RangePrompt::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::RANGE_PROMPT);
    EXPECT_EQ(msg.getPrompt(), "Select:");
    EXPECT_EQ(msg.getMin(), 10);
    EXPECT_EQ(msg.getMax(), 20);
    EXPECT_EQ(msg.getTimeout(), -1);
}

// Test constructing from JSON with integer type
TEST_F(RangePromptTest, FromJsonWithIntegerFields) {
    json j;
    j["type"] = static_cast<int>(MessageType::RANGE_PROMPT);
    j["prompt"] = "Server prompt";
    j["min"] = 0;
    j["max"] = 1000;
    j["timeout"] = 60;
    
    RangePrompt msg = RangePrompt::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::RANGE_PROMPT);
    EXPECT_EQ(msg.getPrompt(), "Server prompt");
    EXPECT_EQ(msg.getMin(), 0);
    EXPECT_EQ(msg.getMax(), 1000);
    EXPECT_EQ(msg.getTimeout(), 60);
}

// Test round-trip serialization with timeout
TEST_F(RangePromptTest, RoundTripSerializationWithTimeout) {
    RangePrompt original("Round trip", 5, 25, 15);
    std::string jsonStr = original.toJson();
    RangePrompt reconstructed = RangePrompt::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getType(), original.getType());
    EXPECT_EQ(reconstructed.getPrompt(), original.getPrompt());
    EXPECT_EQ(reconstructed.getMin(), original.getMin());
    EXPECT_EQ(reconstructed.getMax(), original.getMax());
    EXPECT_EQ(reconstructed.getTimeout(), original.getTimeout());
}

// Test round-trip serialization without timeout
TEST_F(RangePromptTest, RoundTripSerializationNoTimeout) {
    RangePrompt original("Another round trip", 100, 200);
    std::string jsonStr = original.toJson();
    RangePrompt reconstructed = RangePrompt::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getType(), original.getType());
    EXPECT_EQ(reconstructed.getPrompt(), original.getPrompt());
    EXPECT_EQ(reconstructed.getMin(), original.getMin());
    EXPECT_EQ(reconstructed.getMax(), original.getMax());
    EXPECT_EQ(reconstructed.getTimeout(), original.getTimeout());
}

// Test missing type field
TEST_F(RangePromptTest, FromJsonMissingTypeThrows) {
    json j;
    j["prompt"] = "Test";
    j["min"] = 1;
    j["max"] = 10;
    
    EXPECT_THROW({
        RangePrompt::fromJson(j.dump());
    }, MessageParseException);
}

// Test missing prompt field
TEST_F(RangePromptTest, FromJsonMissingPromptThrows) {
    json j;
    j["type"] = "RANGE_PROMPT";
    j["min"] = 1;
    j["max"] = 10;
    
    EXPECT_THROW({
        RangePrompt::fromJson(j.dump());
    }, MessageParseException);
}

// Test missing min field
TEST_F(RangePromptTest, FromJsonMissingMinThrows) {
    json j;
    j["type"] = "RANGE_PROMPT";
    j["prompt"] = "Test";
    j["max"] = 10;
    
    EXPECT_THROW({
        RangePrompt::fromJson(j.dump());
    }, MessageParseException);
}

// Test missing max field
TEST_F(RangePromptTest, FromJsonMissingMaxThrows) {
    json j;
    j["type"] = "RANGE_PROMPT";
    j["prompt"] = "Test";
    j["min"] = 1;
    
    EXPECT_THROW({
        RangePrompt::fromJson(j.dump());
    }, MessageParseException);
}

// Test prompt field wrong type
TEST_F(RangePromptTest, FromJsonPromptNotStringThrows) {
    json j;
    j["type"] = "RANGE_PROMPT";
    j["prompt"] = 12345;
    j["min"] = 1;
    j["max"] = 10;
    
    EXPECT_THROW({
        RangePrompt::fromJson(j.dump());
    }, MessageParseException);
}

// Test min field wrong type
TEST_F(RangePromptTest, FromJsonMinNotIntThrows) {
    json j;
    j["type"] = "RANGE_PROMPT";
    j["prompt"] = "Test";
    j["min"] = "one";
    j["max"] = 10;
    
    EXPECT_THROW({
        RangePrompt::fromJson(j.dump());
    }, MessageParseException);
}

// Test max field wrong type
TEST_F(RangePromptTest, FromJsonMaxNotIntThrows) {
    json j;
    j["type"] = "RANGE_PROMPT";
    j["prompt"] = "Test";
    j["min"] = 1;
    j["max"] = "ten";
    
    EXPECT_THROW({
        RangePrompt::fromJson(j.dump());
    }, MessageParseException);
}

// Test wrong message type
TEST_F(RangePromptTest, FromJsonWrongType) {
    json j;
    j["type"] = "TEXT_MESSAGE";
    j["prompt"] = "Wrong type";
    j["min"] = 1;
    j["max"] = 10;
    
    EXPECT_THROW({
        RangePrompt::fromJson(j.dump());
    }, MessageParseException);
}

// Test empty prompt
TEST_F(RangePromptTest, EmptyPromptIsValid) {
    RangePrompt msg("", 1, 5);
    EXPECT_EQ(msg.getPrompt(), "");
    
    std::string jsonStr = msg.toJson();
    RangePrompt reconstructed = RangePrompt::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getPrompt(), "");
}

// Test conversoin with GenericMessage with timeout
TEST_F(RangePromptTest, ConversionFromGenericMessageWithTimeout) {
    json j;
    j["type"] = "RANGE_PROMPT";
    j["prompt"] = "Via generic";
    j["min"] = 1;
    j["max"] = 5;
    j["timeout"] = 10;
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    EXPECT_EQ(generic.getType(), MessageType::RANGE_PROMPT);
    
    RangePrompt msg = generic.toRangePrompt();
    EXPECT_EQ(msg.getPrompt(), "Via generic");
    EXPECT_EQ(msg.getMin(), 1);
    EXPECT_EQ(msg.getMax(), 5);
    EXPECT_EQ(msg.getTimeout(), 10);
}

// Test integration with GenericMessage without timeout
TEST_F(RangePromptTest, ConversionFromGenericMessageNoTimeout) {
    json j;
    j["type"] = "RANGE_PROMPT";
    j["prompt"] = "Via generic no timeout";
    j["min"] = 50;
    j["max"] = 100;
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    EXPECT_EQ(generic.getType(), MessageType::RANGE_PROMPT);
    
    RangePrompt msg = generic.toRangePrompt();
    EXPECT_EQ(msg.getPrompt(), "Via generic no timeout");
    EXPECT_EQ(msg.getMin(), 50);
    EXPECT_EQ(msg.getMax(), 100);
    EXPECT_EQ(msg.getTimeout(), -1);
}

// Test zero timeout
TEST_F(RangePromptTest, ZeroTimeout) {
    RangePrompt msg("Hurry!", 1, 2, 0);
    EXPECT_EQ(msg.getTimeout(), 0);
    
    std::string jsonStr = msg.toJson();
    RangePrompt reconstructed = RangePrompt::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getTimeout(), 0);
}

// Test large timeout
TEST_F(RangePromptTest, LargeTimeout) {
    RangePrompt msg("Take your time", 1, 1000000, 999999);
    EXPECT_EQ(msg.getTimeout(), 999999);
    
    std::string jsonStr = msg.toJson();
    RangePrompt reconstructed = RangePrompt::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getTimeout(), 999999);
}

// Test negative range values
TEST_F(RangePromptTest, NegativeRangeValues) {
    RangePrompt msg("Pick negative:", -100, -10);
    EXPECT_EQ(msg.getMin(), -100);
    EXPECT_EQ(msg.getMax(), -10);
    
    std::string jsonStr = msg.toJson();
    RangePrompt reconstructed = RangePrompt::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getMin(), -100);
    EXPECT_EQ(reconstructed.getMax(), -10);
}

// Test range with negative and positive values
TEST_F(RangePromptTest, MixedRangeValues) {
    RangePrompt msg("Pick any:", -50, 50);
    EXPECT_EQ(msg.getMin(), -50);
    EXPECT_EQ(msg.getMax(), 50);
}

// Test range where min equals max
TEST_F(RangePromptTest, MinEqualsMax) {
    RangePrompt msg("Only one choice:", 42, 42);
    EXPECT_EQ(msg.getMin(), 42);
    EXPECT_EQ(msg.getMax(), 42);
    
    std::string jsonStr = msg.toJson();
    RangePrompt reconstructed = RangePrompt::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getMin(), 42);
    EXPECT_EQ(reconstructed.getMax(), 42);
}

// Test special characters in prompt
TEST_F(RangePromptTest, SpecialCharactersInPrompt) {
    std::string specialPrompt = "Pick: \"1-10\", [or] (pick) 'carefully'";
    RangePrompt msg(specialPrompt, 1, 10, 5);
    
    std::string jsonStr = msg.toJson();
    RangePrompt reconstructed = RangePrompt::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getPrompt(), specialPrompt);
}

// Test large range
TEST_F(RangePromptTest, LargeRange) {
    RangePrompt msg("Pick from large range:", -1000000, 1000000);
    
    std::string jsonStr = msg.toJson();
    RangePrompt reconstructed = RangePrompt::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getMin(), -1000000);
    EXPECT_EQ(reconstructed.getMax(), 1000000);
}

// Test conversion to wrong type throws exception
TEST_F(RangePromptTest, GenericMessageWrongTypeConversion) {
    json j;
    j["type"] = "TEXT_MESSAGE";
    j["message"] = "This is a broadcast";
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    
    EXPECT_THROW({
        generic.toRangePrompt();
    }, MessageTypeException);
}
