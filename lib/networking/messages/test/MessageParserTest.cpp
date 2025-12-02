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
    j["type"] = "TEXT_MESSAGE";
    
    MessageType type = MessageParser::parseAndValidateType(j, MessageType::TEXT_MESSAGE);
    EXPECT_EQ(type, MessageType::TEXT_MESSAGE);
}

TEST_F(MessageParserTest, ParseAndValidateTypeWithIntegerType) {
    json j;
    j["type"] = static_cast<int>(MessageType::CHOICE_INPUT);
    
    MessageType type = MessageParser::parseAndValidateType(j, MessageType::CHOICE_INPUT);
    EXPECT_EQ(type, MessageType::CHOICE_INPUT);
}

TEST_F(MessageParserTest, ParseAndValidateTypeTypeMismatchThrows) {
    json j;
    j["type"] = "TEXT_MESSAGE";
    
    EXPECT_THROW({
        MessageParser::parseAndValidateType(j, MessageType::SCORE);
    }, MessageParseException);
}

TEST_F(MessageParserTest, ParseAndValidateTypeMissingTypeThrows) {
    json j;
    j["data"] = "something";
    
    EXPECT_THROW({
        MessageParser::parseAndValidateType(j, MessageType::TEXT_MESSAGE);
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

// Test parseRequiredSizeT
TEST_F(MessageParserTest, ParseRequiredSizeTSuccess) {
    json j;
    j["gameId"] = 42;
    
    size_t gameId = MessageParser::parseRequiredSizeT(j, "gameId");
    EXPECT_EQ(gameId, 42);
}

TEST_F(MessageParserTest, ParseRequiredSizeTMissingThrows) {
    json j;
    j["other"] = "value";
    
    EXPECT_THROW({
        MessageParser::parseRequiredSizeT(j, "gameId");
    }, MessageParseException);
}

TEST_F(MessageParserTest, ParseRequiredSizeTWrongTypeThrows) {
    json j;
    j["gameId"] = "not-a-number";
    
    EXPECT_THROW({
        MessageParser::parseRequiredSizeT(j, "gameId");
    }, MessageParseException);
}

TEST_F(MessageParserTest, ParseRequiredSizeTNegativeThrows) {
    json j;
    j["gameId"] = -1;
    
    EXPECT_THROW({
        MessageParser::parseRequiredSizeT(j, "gameId");
    }, MessageParseException);
}

// Test parseOptionalSizeT
TEST_F(MessageParserTest, ParseOptionalSizeTPresent) {
    json j;
    j["playerId"] = 100;
    
    size_t playerId = MessageParser::parseOptionalSizeT(j, "playerId", 0);
    EXPECT_EQ(playerId, 100);
}

TEST_F(MessageParserTest, ParseOptionalSizeTMissingUsesDefault) {
    json j;
    j["other"] = "value";
    
    size_t playerId = MessageParser::parseOptionalSizeT(j, "playerId", 99);
    EXPECT_EQ(playerId, 99);
}

TEST_F(MessageParserTest, ParseOptionalSizeTWrongTypeThrows) {
    json j;
    j["playerId"] = "invalid";
    
    EXPECT_THROW({
        MessageParser::parseOptionalSizeT(j, "playerId", 0);
    }, MessageParseException);
}

TEST_F(MessageParserTest, ParseOptionalSizeTNegativeThrows) {
    json j;
    j["playerId"] = -5;
    
    EXPECT_THROW({
        MessageParser::parseOptionalSizeT(j, "playerId", 0);
    }, MessageParseException);
}

TEST_F(MessageParserTest, ParseOptionalSizeTZeroIsValid) {
    json j;
    j["playerId"] = 0;
    
    size_t playerId = MessageParser::parseOptionalSizeT(j, "playerId", 99);
    EXPECT_EQ(playerId, 0);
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
    std::string jsonStr = R"({"type": "TEXT_MESSAGE", "field": "something"})";
    
    json j = MessageParser::validateAndParse(jsonStr);
    EXPECT_TRUE(j.is_object());
    EXPECT_EQ(j["type"].get<std::string>(), "TEXT_MESSAGE");
}

TEST_F(MessageParserTest, ValidateAndParseInvalidJsonThrows) {
    std::string jsonStr = "{ invalid json }";
    
    EXPECT_THROW({
        MessageParser::validateAndParse(jsonStr);
    }, MessageParseException);
}

// Test template parseRequired<int>
TEST_F(MessageParserTest, TemplateParseRequiredIntSuccess) {
    json j;
    j["count"] = 42;
    
    int count = MessageParser::parseRequired<int>(j, "count");
    EXPECT_EQ(count, 42);
}

TEST_F(MessageParserTest, TemplateParseRequiredIntMissingThrows) {
    json j;
    j["other"] = "value";
    
    EXPECT_THROW({
        MessageParser::parseRequired<int>(j, "count");
    }, MessageParseException);
}

TEST_F(MessageParserTest, TemplateParseRequiredIntWrongTypeThrows) {
    json j;
    j["count"] = "not-a-number";
    
    EXPECT_THROW({
        MessageParser::parseRequired<int>(j, "count");
    }, MessageParseException);
}

// Test template parseOptional<int>
TEST_F(MessageParserTest, TemplateParseOptionalIntPresent) {
    json j;
    j["count"] = 100;
    
    int count = MessageParser::parseOptional<int>(j, "count", 50);
    EXPECT_EQ(count, 100);
}

TEST_F(MessageParserTest, TemplateParseOptionalIntMissingUsesDefault) {
    json j;
    j["other"] = "value";
    
    int count = MessageParser::parseOptional<int>(j, "count", 75);
    EXPECT_EQ(count, 75);
}

TEST_F(MessageParserTest, TemplateParseOptionalIntWrongTypeThrows) {
    json j;
    j["count"] = true;
    
    EXPECT_THROW({
        MessageParser::parseOptional<int>(j, "count", 0);
    }, MessageParseException);
}

// Test template parseRequired<size_t>
TEST_F(MessageParserTest, TemplateParseRequiredSizeTSuccess) {
    json j;
    j["id"] = 999;
    
    size_t id = MessageParser::parseRequired<size_t>(j, "id");
    EXPECT_EQ(id, 999);
}

TEST_F(MessageParserTest, TemplateParseRequiredSizeTMissingThrows) {
    json j;
    j["other"] = "value";
    
    EXPECT_THROW({
        MessageParser::parseRequired<size_t>(j, "id");
    }, MessageParseException);
}

TEST_F(MessageParserTest, TemplateParseRequiredSizeTNegativeThrows) {
    json j;
    j["id"] = -10;
    
    EXPECT_THROW({
        MessageParser::parseRequired<size_t>(j, "id");
    }, MessageParseException);
}

// Test template parseOptional<size_t>
TEST_F(MessageParserTest, TemplateParseOptionalSizeTPresent) {
    json j;
    j["id"] = 555;
    
    size_t id = MessageParser::parseOptional<size_t>(j, "id", 0);
    EXPECT_EQ(id, 555);
}

TEST_F(MessageParserTest, TemplateParseOptionalSizeTMissingUsesDefault) {
    json j;
    j["other"] = "value";
    
    size_t id = MessageParser::parseOptional<size_t>(j, "id", 777);
    EXPECT_EQ(id, 777);
}

TEST_F(MessageParserTest, TemplateParseOptionalSizeTZeroIsValid) {
    json j;
    j["id"] = 0;
    
    size_t id = MessageParser::parseOptional<size_t>(j, "id", 999);
    EXPECT_EQ(id, 0);
}

// Test template parseRequired<bool>
TEST_F(MessageParserTest, TemplateParseRequiredBoolSuccess) {
    json j;
    j["active"] = true;
    
    bool active = MessageParser::parseRequired<bool>(j, "active");
    EXPECT_TRUE(active);
}

TEST_F(MessageParserTest, TemplateParseRequiredBoolMissingThrows) {
    json j;
    j["other"] = "value";
    
    EXPECT_THROW({
        MessageParser::parseRequired<bool>(j, "active");
    }, MessageParseException);
}

TEST_F(MessageParserTest, TemplateParseRequiredBoolWrongTypeThrows) {
    json j;
    j["active"] = 1;
    
    EXPECT_THROW({
        MessageParser::parseRequired<bool>(j, "active");
    }, MessageParseException);
}

// Test template parseOptional<bool>
TEST_F(MessageParserTest, TemplateParseOptionalBoolPresent) {
    json j;
    j["enabled"] = false;
    
    bool enabled = MessageParser::parseOptional<bool>(j, "enabled", true);
    EXPECT_FALSE(enabled);
}

TEST_F(MessageParserTest, TemplateParseOptionalBoolMissingUsesDefault) {
    json j;
    j["other"] = "value";
    
    bool enabled = MessageParser::parseOptional<bool>(j, "enabled", true);
    EXPECT_TRUE(enabled);
}

// Test template parseRequired<std::string>
TEST_F(MessageParserTest, TemplateParseRequiredStringSuccess) {
    json j;
    j["name"] = "TestGame";
    
    std::string name = MessageParser::parseRequired<std::string>(j, "name");
    EXPECT_EQ(name, "TestGame");
}

TEST_F(MessageParserTest, TemplateParseRequiredStringMissingThrows) {
    json j;
    j["other"] = "value";
    
    EXPECT_THROW({
        MessageParser::parseRequired<std::string>(j, "name");
    }, MessageParseException);
}

TEST_F(MessageParserTest, TemplateParseRequiredStringWrongTypeThrows) {
    json j;
    j["name"] = 12345;
    
    EXPECT_THROW({
        MessageParser::parseRequired<std::string>(j, "name");
    }, MessageParseException);
}

// Test template parseOptional<std::string>
TEST_F(MessageParserTest, TemplateParseOptionalStringPresent) {
    json j;
    j["title"] = "Welcome";
    
    std::string title = MessageParser::parseOptional<std::string>(j, "title", "Default");
    EXPECT_EQ(title, "Welcome");
}

TEST_F(MessageParserTest, TemplateParseOptionalStringMissingUsesDefault) {
    json j;
    j["other"] = "value";
    
    std::string title = MessageParser::parseOptional<std::string>(j, "title", "DefaultTitle");
    EXPECT_EQ(title, "DefaultTitle");
}

TEST_F(MessageParserTest, TemplateParseOptionalStringEmptyIsValid) {
    json j;
    j["title"] = "";
    
    std::string title = MessageParser::parseOptional<std::string>(j, "title", "Default");
    EXPECT_EQ(title, "");
}

// Some extra tests to see if our JsonTypeChecker<T> works
// The main reason for these tests is that I realized somewhere along the line that
// nlohmann::json actually doesn't enforce type checking and lets you convert
// from int to bool, double, float, etc...
// Test Bool into Int check
TEST_F(MessageParserTest, TemplateParseRequiredIntRejectsBool) {
    json j;
    j["value"] = true;
    
    EXPECT_THROW({
        MessageParser::parseRequired<int>(j, "value");
    }, MessageParseException);
}

// Test String into Int check
TEST_F(MessageParserTest, TemplateParseRequiredIntRejectsString) {
    json j;
    j["value"] = "42";
    
    EXPECT_THROW({
        MessageParser::parseRequired<int>(j, "value");
    }, MessageParseException);
}

// Test Int into Bool check
TEST_F(MessageParserTest, TemplateParseRequiredBoolRejectsInt) {
    json j;
    j["value"] = 1;
    
    EXPECT_THROW({
        MessageParser::parseRequired<bool>(j, "value");
    }, MessageParseException);
}

// Test String into Bool check
TEST_F(MessageParserTest, TemplateParseRequiredBoolRejectsString) {
    json j;
    j["value"] = "true";
    
    EXPECT_THROW({
        MessageParser::parseRequired<bool>(j, "value");
    }, MessageParseException);
}

// Test Int into String check
TEST_F(MessageParserTest, TemplateParseRequiredStringRejectsInt) {
    json j;
    j["value"] = 123;
    
    EXPECT_THROW({
        MessageParser::parseRequired<std::string>(j, "value");
    }, MessageParseException);
}

// Test Bool into String check
TEST_F(MessageParserTest, TemplateParseRequiredStringRejectsBool) {
    json j;
    j["value"] = false;
    
    EXPECT_THROW({
        MessageParser::parseRequired<std::string>(j, "value");
    }, MessageParseException);
}