#include <gtest/gtest.h>
#include "JoinedGame.h"
#include "GenericMessage.h"
#include <nlohmann/json.hpp>

using namespace networking;
using json = nlohmann::json;

class JoinedGameTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

// Test constructor
TEST_F(JoinedGameTest, ConstructWithValidData) {
    JoinedGame msg(123);
    
    EXPECT_EQ(msg.getType(), MessageType::JOINED_GAME);
    EXPECT_EQ(msg.getGameId(), 123);
}

// Test transforming to JSON
TEST_F(JoinedGameTest, ToJsonProducesValidJson) {
    JoinedGame msg(456);
    std::string jsonStr = msg.toJson();
    
    json j = json::parse(jsonStr);
    EXPECT_EQ(j["type"].get<std::string>(), "JOINED_GAME");
    EXPECT_EQ(j["gameId"].get<int>(), 456);
}

// Test constructing from JSON with string type
TEST_F(JoinedGameTest, FromJsonWithStringFields) {
    json j;
    j["type"] = "JOINED_GAME";
    j["gameId"] = 789;
    
    JoinedGame msg = JoinedGame::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::JOINED_GAME);
    EXPECT_EQ(msg.getGameId(), 789);
}

// Test constructing from JSON with integer type
TEST_F(JoinedGameTest, FromJsonWithIntegerFields) {
    json j;
    j["type"] = static_cast<int>(MessageType::JOINED_GAME);
    j["gameId"] = 555;
    
    JoinedGame msg = JoinedGame::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::JOINED_GAME);
    EXPECT_EQ(msg.getGameId(), 555);
}

// Test both constructing and transforming to/from JSON
TEST_F(JoinedGameTest, RoundTripSerializationDeserialization) {
    JoinedGame original(42);
    std::string jsonStr = original.toJson();
    JoinedGame reconstructed = JoinedGame::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getType(), original.getType());
    EXPECT_EQ(reconstructed.getGameId(), original.getGameId());
}

// Test missing type field
TEST_F(JoinedGameTest, FromJsonMissingTypeThrows) {
    json j;
    j["gameId"] = 100;
    
    EXPECT_THROW({
        JoinedGame::fromJson(j.dump());
    }, MessageParseException);
}

// Test missing gameId field
TEST_F(JoinedGameTest, FromJsonMissingGameIdThrows) {
    json j;
    j["type"] = "JOINED_GAME";
    
    EXPECT_THROW({
        JoinedGame::fromJson(j.dump());
    }, MessageParseException);
}

// Test gameId field wrong type
TEST_F(JoinedGameTest, FromJsonGameIdNotIntegerThrows) {
    json j;
    j["type"] = "JOINED_GAME";
    j["gameId"] = "not-a-number";
    
    EXPECT_THROW({
        JoinedGame::fromJson(j.dump());
    }, MessageParseException);
}

// Test gameId field negative
TEST_F(JoinedGameTest, FromJsonGameIdNegativeThrows) {
    json j;
    j["type"] = "JOINED_GAME";
    j["gameId"] = -1;
    
    EXPECT_THROW({
        JoinedGame::fromJson(j.dump());
    }, MessageParseException);
}

// Test zero gameId is valid
TEST_F(JoinedGameTest, ZeroGameIdIsValid) {
    JoinedGame msg(0);
    EXPECT_EQ(msg.getGameId(), 0);
    
    std::string jsonStr = msg.toJson();
    JoinedGame reconstructed = JoinedGame::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getGameId(), 0);
}

// Test integration with GenericMessage
TEST_F(JoinedGameTest, ConversionFromGenericMessage) {
    json j;
    j["type"] = "JOINED_GAME";
    j["gameId"] = 999;
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    EXPECT_EQ(generic.getType(), MessageType::JOINED_GAME);
    
    JoinedGame msg = generic.toJoinedGame();
    EXPECT_EQ(msg.getGameId(), 999);
}
