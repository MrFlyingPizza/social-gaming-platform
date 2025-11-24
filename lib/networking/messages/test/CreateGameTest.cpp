#include <gtest/gtest.h>
#include "CreateGame.h"
#include "GenericMessage.h"
#include <nlohmann/json.hpp>

using namespace networking;
using json = nlohmann::json;

class CreateGameTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

// Test constructor
TEST_F(CreateGameTest, ConstructWithValidData) {
    CreateGame msg;
    
    EXPECT_EQ(msg.getType(), MessageType::CREATE_GAME);
}

// Test transforming to JSON
TEST_F(CreateGameTest, ToJsonProducesValidJson) {
    CreateGame msg;
    std::string jsonStr = msg.toJson();
    
    json j = json::parse(jsonStr);
    EXPECT_EQ(j["type"].get<std::string>(), "CREATE_GAME");
}

// Test constructing from JSON with string type
TEST_F(CreateGameTest, FromJsonWithStringFields) {
    json j;
    j["type"] = "CREATE_GAME";
    
    CreateGame msg = CreateGame::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::CREATE_GAME);
}

// Test constructing from JSON with integer type
TEST_F(CreateGameTest, FromJsonWithIntegerFields) {
    json j;
    j["type"] = static_cast<int>(MessageType::CREATE_GAME);
    
    CreateGame msg = CreateGame::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::CREATE_GAME);
}

// Test both constructing and transforming to/from JSON
TEST_F(CreateGameTest, RoundTripSerializationDeserialization) {
    CreateGame original;
    std::string jsonStr = original.toJson();
    CreateGame reconstructed = CreateGame::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getType(), original.getType());
}

// Test missing type field
TEST_F(CreateGameTest, FromJsonMissingTypeThrows) {
    json j;
    j["extra"] = "data";
    
    EXPECT_THROW({
        CreateGame::fromJson(j.dump());
    }, MessageParseException);
}

// Test extra fields are ignored
TEST_F(CreateGameTest, ExtraFieldsAreIgnored) {
    json j;
    j["type"] = "CREATE_GAME";
    j["extra_field"] = "should be ignored";
    
    CreateGame msg = CreateGame::fromJson(j.dump());
    EXPECT_EQ(msg.getType(), MessageType::CREATE_GAME);
}

// Test integration with GenericMessage
TEST_F(CreateGameTest, ConversionFromGenericMessage) {
    json j;
    j["type"] = "CREATE_GAME";
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    EXPECT_EQ(generic.getType(), MessageType::CREATE_GAME);
    
    CreateGame msg = generic.toCreateGame();
    EXPECT_EQ(msg.getType(), MessageType::CREATE_GAME);
}
