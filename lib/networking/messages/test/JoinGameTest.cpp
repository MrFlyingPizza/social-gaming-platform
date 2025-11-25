#include <gtest/gtest.h>
#include "JoinGame.h"
#include "GenericMessage.h"
#include <nlohmann/json.hpp>

using namespace networking;
using json = nlohmann::json;

class JoinGameTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

// Test constructor
TEST_F(JoinGameTest, ConstructWithValidData) {
    JoinGame msg(123);
    
    EXPECT_EQ(msg.getType(), MessageType::JOIN_GAME);
    EXPECT_EQ(msg.getGameId(), 123);
}

// Test transforming to JSON
TEST_F(JoinGameTest, ToJsonProducesValidJson) {
    JoinGame msg(456);
    std::string jsonStr = msg.toJson();
    
    json j = json::parse(jsonStr);
    EXPECT_EQ(j["type"].get<std::string>(), "JOIN_GAME");
    EXPECT_EQ(j["gameId"].get<int>(), 456);
}

// Test constructing from JSON with string type
TEST_F(JoinGameTest, FromJsonWithStringFields) {
    json j;
    j["type"] = "JOIN_GAME";
    j["gameId"] = 789;
    
    JoinGame msg = JoinGame::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::JOIN_GAME);
    EXPECT_EQ(msg.getGameId(), 789);
}

// Test constructing from JSON with integer type
TEST_F(JoinGameTest, FromJsonWithIntegerFields) {
    json j;
    j["type"] = static_cast<int>(MessageType::JOIN_GAME);
    j["gameId"] = 555;
    
    JoinGame msg = JoinGame::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::JOIN_GAME);
    EXPECT_EQ(msg.getGameId(), 555);
}

// Test both constructing and transforming to/from JSON
TEST_F(JoinGameTest, RoundTripSerializationDeserialization) {
    JoinGame original(42);
    std::string jsonStr = original.toJson();
    JoinGame reconstructed = JoinGame::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getType(), original.getType());
    EXPECT_EQ(reconstructed.getGameId(), original.getGameId());
}

// Test missing type field
TEST_F(JoinGameTest, FromJsonMissingTypeThrows) {
    json j;
    j["gameId"] = 100;
    
    EXPECT_THROW({
        JoinGame::fromJson(j.dump());
    }, MessageParseException);
}

// Test missing gameId field
TEST_F(JoinGameTest, FromJsonMissingGameIdThrows) {
    json j;
    j["type"] = "JOIN_GAME";
    
    EXPECT_THROW({
        JoinGame::fromJson(j.dump());
    }, MessageParseException);
}

// Test gameId field wrong type
TEST_F(JoinGameTest, FromJsonGameIdNotIntegerThrows) {
    json j;
    j["type"] = "JOIN_GAME";
    j["gameId"] = "not-a-number";
    
    EXPECT_THROW({
        JoinGame::fromJson(j.dump());
    }, MessageParseException);
}

// Test gameId field negative
TEST_F(JoinGameTest, FromJsonGameIdNegativeThrows) {
    json j;
    j["type"] = "JOIN_GAME";
    j["gameId"] = -1;
    
    EXPECT_THROW({
        JoinGame::fromJson(j.dump());
    }, MessageParseException);
}

// Test zero gameId is valid
TEST_F(JoinGameTest, ZeroGameIdIsValid) {
    JoinGame msg(0);
    EXPECT_EQ(msg.getGameId(), 0);
    
    std::string jsonStr = msg.toJson();
    JoinGame reconstructed = JoinGame::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getGameId(), 0);
}

// Test integration with GenericMessage
TEST_F(JoinGameTest, ConversionFromGenericMessage) {
    json j;
    j["type"] = "JOIN_GAME";
    j["gameId"] = 999;
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    EXPECT_EQ(generic.getType(), MessageType::JOIN_GAME);
    
    JoinGame msg = generic.toJoinGame();
    EXPECT_EQ(msg.getGameId(), 999);
}
