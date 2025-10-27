#include <gtest/gtest.h>
#include "MessageParser.h"
#include <nlohmann/json.hpp>

using namespace networking;
using json = nlohmann::json;

class MessageParserTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

// Test parseAndValidateType
TEST_F(MessageParserTest, ParseAndValidateTypeWithStringType) {
    json j;
    j["type"] = "BROADCAST";
    
    MessageType type = MessageParser::parseAndValidateType(j, MessageType::BROADCAST);
    EXPECT_EQ(type, MessageType::BROADCAST);
}

TEST_F(MessageParserTest, ParseAndValidateTypeWithIntegerType) {
    json j;
    j["type"] = static_cast<int>(MessageType::CHOICE_INPUT);
    
    MessageType type = MessageParser::parseAndValidateType(j, MessageType::CHOICE_INPUT);
    EXPECT_EQ(type, MessageType::CHOICE_INPUT);
}

TEST_F(MessageParserTest, ParseAndValidateTypeTypeMismatchThrows) {
    json j;
    j["type"] = "BROADCAST";
    
    EXPECT_THROW({
        MessageParser::parseAndValidateType(j, MessageType::SCORE);
    }, MessageParseException);
}

TEST_F(MessageParserTest, ParseAndValidateTypeMissingTypeThrows) {
    json j;
    j["sender"] = "SERVER";
    
    EXPECT_THROW({
        MessageParser::parseAndValidateType(j, MessageType::BROADCAST);
    }, MessageParseException);
}

// Test parseSender
TEST_F(MessageParserTest, ParseSenderWithStringValue) {
    json j;
    j["sender"] = "CLIENT";
    
    MessageSender sender = MessageParser::parseSender(j);
    EXPECT_EQ(sender, MessageSender::CLIENT);
}

TEST_F(MessageParserTest, ParseSenderWithIntegerValue) {
    json j;
    j["sender"] = static_cast<int>(MessageSender::SERVER);
    
    MessageSender sender = MessageParser::parseSender(j);
    EXPECT_EQ(sender, MessageSender::SERVER);
}

TEST_F(MessageParserTest, ParseSenderMissingSenderThrows) {
    json j;
    j["type"] = "BROADCAST";
    
    EXPECT_THROW({
        MessageParser::parseSender(j);
    }, MessageParseException);
}

TEST_F(MessageParserTest, ParseSenderInvalidValueThrows) {
    json j;
    j["sender"] = "INVALID";
    
    EXPECT_THROW({
        MessageParser::parseSender(j);
    }, MessageParseException);
}

// Test parseRequiredString
TEST_F(MessageParserTest, ParseRequiredStringSuccess) {
    json j;
    j["name"] = "Help me";
    
    std::string name = MessageParser::parseRequiredString(j, "name");
    EXPECT_EQ(name, "Help me");
}

TEST_F(MessageParserTest, ParseRequiredStringMissingThrows) {
    json j;
    j["other"] = "value";
    
    EXPECT_THROW({
        MessageParser::parseRequiredString(j, "name");
    }, MessageParseException);
}

TEST_F(MessageParserTest, ParseRequiredStringWrongTypeThrows) {
    json j;
    j["name"] = 123;
    
    EXPECT_THROW({
        MessageParser::parseRequiredString(j, "name");
    }, MessageParseException);
}

// Test parseOptionalString
TEST_F(MessageParserTest, ParseOptionalStringPresent) {
    json j;
    j["prompt"] = "Enter something";
    
    std::string prompt = MessageParser::parseOptionalString(j, "prompt", "default");
    EXPECT_EQ(prompt, "Enter something");
}

TEST_F(MessageParserTest, ParseOptionalStringMissingUsesDefault) {
    json j;
    j["other"] = "value";
    
    std::string prompt = MessageParser::parseOptionalString(j, "prompt", "default");
    EXPECT_EQ(prompt, "default");
}

// Test parseRequiredInt
TEST_F(MessageParserTest, ParseRequiredIntSuccess) {
    json j;
    j["timeout"] = 30;
    
    int timeout = MessageParser::parseRequiredInt(j, "timeout");
    EXPECT_EQ(timeout, 30);
}

TEST_F(MessageParserTest, ParseRequiredIntMissingThrows) {
    json j;
    j["other"] = "value";
    
    EXPECT_THROW({
        MessageParser::parseRequiredInt(j, "timeout");
    }, MessageParseException);
}

// Test parseOptionalInt
TEST_F(MessageParserTest, ParseOptionalIntPresent) {
    json j;
    j["rounds"] = 5;
    
    int rounds = MessageParser::parseOptionalInt(j, "rounds", 3);
    EXPECT_EQ(rounds, 5);
}

TEST_F(MessageParserTest, ParseOptionalIntMissingUsesDefault) {
    json j;
    j["other"] = "value";
    
    int rounds = MessageParser::parseOptionalInt(j, "rounds", 3);
    EXPECT_EQ(rounds, 3);
}

// Test parseRequiredBool
TEST_F(MessageParserTest, ParseRequiredBoolSuccess) {
    json j;
    j["enabled"] = true;
    
    bool enabled = MessageParser::parseRequiredBool(j, "enabled");
    EXPECT_TRUE(enabled);
}

// Test parseRequiredArray
TEST_F(MessageParserTest, ParseRequiredArraySuccess) {
    json j;
    j["choices"] = json::array({"A", "B", "C"});
    
    json choices = MessageParser::parseRequiredArray(j, "choices");
    EXPECT_TRUE(choices.is_array());
    EXPECT_EQ(choices.size(), 3);
}

TEST_F(MessageParserTest, ParseRequiredArrayMissingThrows) {
    json j;
    j["other"] = "value";
    
    EXPECT_THROW({
        MessageParser::parseRequiredArray(j, "choices");
    }, MessageParseException);
}

// Test validateAndParse
TEST_F(MessageParserTest, ValidateAndParseValidJson) {
    std::string jsonStr = R"({"type": "BROADCAST", "sender": "SERVER"})";
    
    json j = MessageParser::validateAndParse(jsonStr);
    EXPECT_TRUE(j.is_object());
    EXPECT_EQ(j["type"].get<std::string>(), "BROADCAST");
}

TEST_F(MessageParserTest, ValidateAndParseInvalidJsonThrows) {
    std::string jsonStr = "{ invalid json }";
    
    EXPECT_THROW({
        MessageParser::validateAndParse(jsonStr);
    }, MessageParseException);
}