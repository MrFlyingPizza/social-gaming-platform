#include <gtest/gtest.h>
#include "TextPrompt.h"
#include "GenericMessage.h"
#include <nlohmann/json.hpp>

using namespace networking;
using json = nlohmann::json;

class TextPromptTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

// Test constructor with timeout
TEST_F(TextPromptTest, ConstructWithValidDataAndTimeout) {
    TextPrompt msg("Enter your name:", 30);
    
    EXPECT_EQ(msg.getType(), MessageType::TEXT_PROMPT);
    EXPECT_EQ(msg.getPrompt(), "Enter your name:");
    EXPECT_EQ(msg.getTimeout(), 30);
}

// Test constructor without timeout
TEST_F(TextPromptTest, ConstructWithValidDataNoTimeout) {
    TextPrompt msg("Enter your answer:");
    
    EXPECT_EQ(msg.getType(), MessageType::TEXT_PROMPT);
    EXPECT_EQ(msg.getPrompt(), "Enter your answer:");
    EXPECT_EQ(msg.getTimeout(), -1);
}

// Test transforming to JSON with timeout
TEST_F(TextPromptTest, ToJsonProducesValidJsonWithTimeout) {
    TextPrompt msg("Input text:", 15);
    std::string jsonStr = msg.toJson();
    
    json j = json::parse(jsonStr);
    EXPECT_EQ(j["type"].get<std::string>(), "TEXT_PROMPT");
    EXPECT_EQ(j["prompt"].get<std::string>(), "Input text:");
    EXPECT_EQ(j["timeout"].get<int>(), 15);
}

// Test transforming to JSON without timeout
TEST_F(TextPromptTest, ToJsonProducesValidJsonWithoutTimeout) {
    TextPrompt msg("Just type something:");
    std::string jsonStr = msg.toJson();
    
    json j = json::parse(jsonStr);
    EXPECT_EQ(j["type"].get<std::string>(), "TEXT_PROMPT");
    EXPECT_EQ(j["prompt"].get<std::string>(), "Just type something:");
    EXPECT_FALSE(j.contains("timeout"));
}

// Test constructing from JSON with string type and timeout
TEST_F(TextPromptTest, FromJsonWithStringFieldsAndTimeout) {
    json j;
    j["type"] = "TEXT_PROMPT";
    j["prompt"] = "What is your name?";
    j["timeout"] = 20;
    
    TextPrompt msg = TextPrompt::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::TEXT_PROMPT);
    EXPECT_EQ(msg.getPrompt(), "What is your name?");
    EXPECT_EQ(msg.getTimeout(), 20);
}

// Test constructing from JSON with string type without timeout
TEST_F(TextPromptTest, FromJsonWithStringFieldsNoTimeout) {
    json j;
    j["type"] = "TEXT_PROMPT";
    j["prompt"] = "Enter text:";
    
    TextPrompt msg = TextPrompt::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::TEXT_PROMPT);
    EXPECT_EQ(msg.getPrompt(), "Enter text:");
    EXPECT_EQ(msg.getTimeout(), -1);
}

// Test constructing from JSON with integer type
TEST_F(TextPromptTest, FromJsonWithIntegerFields) {
    json j;
    j["type"] = static_cast<int>(MessageType::TEXT_PROMPT);
    j["prompt"] = "Server prompt";
    j["timeout"] = 45;
    
    TextPrompt msg = TextPrompt::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::TEXT_PROMPT);
    EXPECT_EQ(msg.getPrompt(), "Server prompt");
    EXPECT_EQ(msg.getTimeout(), 45);
}

// Test round trip serialization/deserializiation with timeout
TEST_F(TextPromptTest, RoundTripSerializationDeserializationWithTimeout) {
    TextPrompt original("Round trip test", 25);
    std::string jsonStr = original.toJson();
    TextPrompt reconstructed = TextPrompt::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getType(), original.getType());
    EXPECT_EQ(reconstructed.getPrompt(), original.getPrompt());
    EXPECT_EQ(reconstructed.getTimeout(), original.getTimeout());
}

// Test round trip serialization/deserializiation without timeout
TEST_F(TextPromptTest, RoundTripSerializationDeserializationNoTimeout) {
    TextPrompt original("Another round trip test");
    std::string jsonStr = original.toJson();
    TextPrompt reconstructed = TextPrompt::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getType(), original.getType());
    EXPECT_EQ(reconstructed.getPrompt(), original.getPrompt());
    EXPECT_EQ(reconstructed.getTimeout(), original.getTimeout());
}

// Test missing type field
TEST_F(TextPromptTest, FromJsonMissingTypeThrows) {
    json j;
    j["prompt"] = "Test";
    
    EXPECT_THROW({
        TextPrompt::fromJson(j.dump());
    }, MessageParseException);
}

// Test missing prompt field
TEST_F(TextPromptTest, FromJsonMissingPromptThrows) {
    json j;
    j["type"] = "TEXT_PROMPT";
    
    EXPECT_THROW({
        TextPrompt::fromJson(j.dump());
    }, MessageParseException);
}

// Test prompt field wrong type
TEST_F(TextPromptTest, FromJsonPromptNotStringThrows) {
    json j;
    j["type"] = "TEXT_PROMPT";
    j["prompt"] = 12345;
    
    EXPECT_THROW({
        TextPrompt::fromJson(j.dump());
    }, MessageParseException);
}

// Test wrong message type
TEST_F(TextPromptTest, FromJsonWrongType) {
    json j;
    j["type"] = "TEXT_MESSAGE";
    j["prompt"] = "Wrong type";
    
    EXPECT_THROW({
        TextPrompt::fromJson(j.dump());
    }, MessageParseException);
}

// Test empty prompt
TEST_F(TextPromptTest, EmptyPromptIsValid) {
    TextPrompt msg("");
    EXPECT_EQ(msg.getPrompt(), "");
    
    std::string jsonStr = msg.toJson();
    TextPrompt reconstructed = TextPrompt::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getPrompt(), "");
}

// Test conversoin with GenericMessage with timeout
TEST_F(TextPromptTest, ConversionFromGenericMessageWithTimeout) {
    json j;
    j["type"] = "TEXT_PROMPT";
    j["prompt"] = "Via generic";
    j["timeout"] = 10;
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    EXPECT_EQ(generic.getType(), MessageType::TEXT_PROMPT);
    
    TextPrompt msg = generic.toTextPrompt();
    EXPECT_EQ(msg.getPrompt(), "Via generic");
    EXPECT_EQ(msg.getTimeout(), 10);
}

// Test conversion with GenericMessage without timeout
TEST_F(TextPromptTest, ConversionFromGenericMessageNoTimeout) {
    json j;
    j["type"] = "TEXT_PROMPT";
    j["prompt"] = "Via generic no timeout";
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    EXPECT_EQ(generic.getType(), MessageType::TEXT_PROMPT);
    
    TextPrompt msg = generic.toTextPrompt();
    EXPECT_EQ(msg.getPrompt(), "Via generic no timeout");
    EXPECT_EQ(msg.getTimeout(), -1);
}

// Test zero timeout
TEST_F(TextPromptTest, ZeroTimeout) {
    TextPrompt msg("Hurry!", 0);
    EXPECT_EQ(msg.getTimeout(), 0);
    
    std::string jsonStr = msg.toJson();
    TextPrompt reconstructed = TextPrompt::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getTimeout(), 0);
}

// Test large timeout
TEST_F(TextPromptTest, LargeTimeout) {
    TextPrompt msg("Take your time", 999999);
    EXPECT_EQ(msg.getTimeout(), 999999);
    
    std::string jsonStr = msg.toJson();
    TextPrompt reconstructed = TextPrompt::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getTimeout(), 999999);
}

// Test special characters in prompt
TEST_F(TextPromptTest, SpecialCharactersInPrompt) {
    std::string specialPrompt = "Enter: \"quoted\", 'apostrophe', \\backslash, \ttab, \nnewline";
    TextPrompt msg(specialPrompt, 5);
    
    std::string jsonStr = msg.toJson();
    TextPrompt reconstructed = TextPrompt::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getPrompt(), specialPrompt);
}

// Test multiline prompt
TEST_F(TextPromptTest, MultilinePrompt) {
    std::string multilinePrompt = "Please enter your response:\nYou have limited time.\nMake it count!";
    TextPrompt msg(multilinePrompt, 30);
    
    std::string jsonStr = msg.toJson();
    TextPrompt reconstructed = TextPrompt::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getPrompt(), multilinePrompt);
}

// Test conversion to wrong type throws exception
TEST_F(TextPromptTest, GenericMessageWrongTypeConversion) {
    json j;
    j["type"] = "TEXT_MESSAGE";
    j["message"] = "This is a broadcast";
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    
    EXPECT_THROW({
        generic.toTextPrompt();
    }, MessageTypeException);
}
