#include <gtest/gtest.h>
#include "TextMessage.h"
#include "GenericMessage.h"
#include <nlohmann/json.hpp>

using namespace networking;
using json = nlohmann::json;

class TextMessageTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

// Test constructor
TEST_F(TextMessageTest, ConstructWithValidData) {
    TextMessage msg("Hello, players!");
    
    EXPECT_EQ(msg.getType(), MessageType::TEXT_MESSAGE);
    EXPECT_EQ(msg.getMessage(), "Hello, players!");
}

// Test transforming to JSON
TEST_F(TextMessageTest, ToJsonProducesValidJson) {
    TextMessage msg("Game starting!");
    std::string jsonStr = msg.toJson();
    
    json j = json::parse(jsonStr);
    EXPECT_EQ(j["type"].get<std::string>(), "TEXT_MESSAGE");
    EXPECT_EQ(j["message"].get<std::string>(), "Game starting!");
}

// Test constructing from JSON with string type
TEST_F(TextMessageTest, FromJsonWithStringFields) {
    json j;
    j["type"] = "TEXT_MESSAGE";
    j["message"] = "Player wants to broadcast";
    
    TextMessage msg = TextMessage::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::TEXT_MESSAGE);
    EXPECT_EQ(msg.getMessage(), "Player wants to broadcast");
}

// Test constructing from JSON with integer type
TEST_F(TextMessageTest, FromJsonWithIntegerFields) {
    json j;
    j["type"] = static_cast<int>(MessageType::TEXT_MESSAGE);
    j["message"] = "Server broadcast";
    
    TextMessage msg = TextMessage::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::TEXT_MESSAGE);
    EXPECT_EQ(msg.getMessage(), "Server broadcast");
}

// Test both constructing and transforming to/from JSON
TEST_F(TextMessageTest, RoundTripSerializationDeserialization) {
    TextMessage original("Round trip test");
    std::string jsonStr = original.toJson();
    TextMessage reconstructed = TextMessage::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getType(), original.getType());
    EXPECT_EQ(reconstructed.getMessage(), original.getMessage());
}

// Test missing type field
TEST_F(TextMessageTest, FromJsonMissingTypeThrows) {
    json j;
    j["message"] = "Test";
    
    EXPECT_THROW({
        TextMessage::fromJson(j.dump());
    }, MessageParseException);
}

// Test missing message field
TEST_F(TextMessageTest, FromJsonMissingMessageThrows) {
    json j;
    j["type"] = "TEXT_MESSAGE";
    
    EXPECT_THROW({
        TextMessage::fromJson(j.dump());
    }, MessageParseException);
}

// Test message field wrong type (it expects a string for `message`)
TEST_F(TextMessageTest, FromJsonMessageNotStringThrows) {
    json j;
    j["type"] = "TEXT_MESSAGE";
    j["sender"] = "SERVER";
    j["message"] = 12345;
    
    EXPECT_THROW({
        TextMessage::fromJson(j.dump());
    }, MessageParseException);
}

// Test empty message
TEST_F(TextMessageTest, EmptyMessageIsValid) {
    TextMessage msg("");
    EXPECT_EQ(msg.getMessage(), "");
    
    std::string jsonStr = msg.toJson();
    TextMessage reconstructed = TextMessage::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getMessage(), "");
}

// Test integration with GenericMessage
TEST_F(TextMessageTest, ConversionFromGenericMessage) {
    json j;
    j["type"] = "TEXT_MESSAGE";
    j["message"] = "Via generic";
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    EXPECT_EQ(generic.getType(), MessageType::TEXT_MESSAGE);
    
    TextMessage msg = generic.toTextMessage();
    EXPECT_EQ(msg.getMessage(), "Via generic");
}
