#include <gtest/gtest.h>
#include "BroadcastMessage.h"
#include "GenericMessage.h"
#include <nlohmann/json.hpp>

using namespace networking;
using json = nlohmann::json;

class BroadcastMessageTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

// Test constructor
TEST_F(BroadcastMessageTest, ConstructWithValidData) {
    BroadcastMessage msg("Hello, players!");
    
    EXPECT_EQ(msg.getType(), MessageType::BROADCAST);
    EXPECT_EQ(msg.getMessage(), "Hello, players!");
}

// Test transforming to JSON
TEST_F(BroadcastMessageTest, ToJsonProducesValidJson) {
    BroadcastMessage msg("Game starting!");
    std::string jsonStr = msg.toJson();
    
    json j = json::parse(jsonStr);
    EXPECT_EQ(j["type"].get<std::string>(), "BROADCAST");
    EXPECT_EQ(j["message"].get<std::string>(), "Game starting!");
}

// Test constructing from JSON with string type
TEST_F(BroadcastMessageTest, FromJsonWithStringFields) {
    json j;
    j["type"] = "BROADCAST";
    j["message"] = "Player wants to broadcast";
    
    BroadcastMessage msg = BroadcastMessage::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::BROADCAST);
    EXPECT_EQ(msg.getMessage(), "Player wants to broadcast");
}

// Test constructing from JSON with integer type
TEST_F(BroadcastMessageTest, FromJsonWithIntegerFields) {
    json j;
    j["type"] = static_cast<int>(MessageType::BROADCAST);
    j["message"] = "Server broadcast";
    
    BroadcastMessage msg = BroadcastMessage::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::BROADCAST);
    EXPECT_EQ(msg.getMessage(), "Server broadcast");
}

// Test both constructing and transforming to/from JSON
TEST_F(BroadcastMessageTest, RoundTripSerializationDeserialization) {
    BroadcastMessage original("Round trip test");
    std::string jsonStr = original.toJson();
    BroadcastMessage reconstructed = BroadcastMessage::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getType(), original.getType());
    EXPECT_EQ(reconstructed.getMessage(), original.getMessage());
}

// Test missing type field
TEST_F(BroadcastMessageTest, FromJsonMissingTypeThrows) {
    json j;
    j["message"] = "Test";
    
    EXPECT_THROW({
        BroadcastMessage::fromJson(j.dump());
    }, MessageParseException);
}

// Test missing message field
TEST_F(BroadcastMessageTest, FromJsonMissingMessageThrows) {
    json j;
    j["type"] = "BROADCAST";
    
    EXPECT_THROW({
        BroadcastMessage::fromJson(j.dump());
    }, MessageParseException);
}

// Test message field wrong type (it expects a string for `message`)
TEST_F(BroadcastMessageTest, FromJsonMessageNotStringThrows) {
    json j;
    j["type"] = "BROADCAST";
    j["sender"] = "SERVER";
    j["message"] = 12345;
    
    EXPECT_THROW({
        BroadcastMessage::fromJson(j.dump());
    }, MessageParseException);
}

// Test empty message
TEST_F(BroadcastMessageTest, EmptyMessageIsValid) {
    BroadcastMessage msg("");
    EXPECT_EQ(msg.getMessage(), "");
    
    std::string jsonStr = msg.toJson();
    BroadcastMessage reconstructed = BroadcastMessage::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getMessage(), "");
}

// Test integration with GenericMessage
TEST_F(BroadcastMessageTest, ConversionFromGenericMessage) {
    json j;
    j["type"] = "BROADCAST";
    j["message"] = "Via generic";
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    EXPECT_EQ(generic.getType(), MessageType::BROADCAST);
    
    BroadcastMessage msg = generic.toBroadcastMessage();
    EXPECT_EQ(msg.getMessage(), "Via generic");
}