#include <gtest/gtest.h>
#include "ChoiceInput.h"
#include "GenericMessage.h"
#include <nlohmann/json.hpp>

using namespace networking;
using json = nlohmann::json;

class ChoiceInputTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

// Test constructor
TEST_F(ChoiceInputTest, ConstructWithValidData) {
    ChoiceInput msg("Rock");
    
    EXPECT_EQ(msg.getType(), MessageType::CHOICE_INPUT);
    EXPECT_EQ(msg.getChoice(), "Rock");
}

// Test transforming to JSON
TEST_F(ChoiceInputTest, ToJsonProducesValidJson) {
    ChoiceInput msg("Paper");
    std::string jsonStr = msg.toJson();
    
    json j = json::parse(jsonStr);
    EXPECT_EQ(j["type"].get<std::string>(), "CHOICE_INPUT");
    EXPECT_EQ(j["choice"].get<std::string>(), "Paper");
}

// Test constructing from JSON with string type
TEST_F(ChoiceInputTest, FromJsonWithStringFields) {
    json j;
    j["type"] = "CHOICE_INPUT";
    j["choice"] = "Scissors";
    
    ChoiceInput msg = ChoiceInput::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::CHOICE_INPUT);
    EXPECT_EQ(msg.getChoice(), "Scissors");
}

// Test constructing from JSON with integer type
TEST_F(ChoiceInputTest, FromJsonWithIntegerFields) {
    json j;
    j["type"] = static_cast<int>(MessageType::CHOICE_INPUT);
    j["choice"] = "Rock";
    
    ChoiceInput msg = ChoiceInput::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::CHOICE_INPUT);
    EXPECT_EQ(msg.getChoice(), "Rock");
}

// Test both constructing and transforming to/from JSON
TEST_F(ChoiceInputTest, RoundTripSerializationDeserialization) {
    ChoiceInput original("Paper");
    std::string jsonStr = original.toJson();
    ChoiceInput reconstructed = ChoiceInput::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getType(), original.getType());
    EXPECT_EQ(reconstructed.getChoice(), original.getChoice());
}

// Test missing type field
TEST_F(ChoiceInputTest, FromJsonMissingTypeThrows) {
    json j;
    j["choice"] = "Rock";
    
    EXPECT_THROW({
        ChoiceInput::fromJson(j.dump());
    }, MessageParseException);
}

// Test missing choice field
TEST_F(ChoiceInputTest, FromJsonMissingChoiceThrows) {
    json j;
    j["type"] = "CHOICE_INPUT";
    
    EXPECT_THROW({
        ChoiceInput::fromJson(j.dump());
    }, MessageParseException);
}

// Test choice field wrong type (it expects a string for `choice`)
// Any further type conversions will be done later
TEST_F(ChoiceInputTest, FromJsonChoiceNotStringThrows) {
    json j;
    j["type"] = "CHOICE_INPUT";
    j["choice"] = 12345;
    
    EXPECT_THROW({
        ChoiceInput::fromJson(j.dump());
    }, MessageParseException);
}

// Test empty choice
TEST_F(ChoiceInputTest, EmptyChoiceIsValid) {
    ChoiceInput msg("");
    EXPECT_EQ(msg.getChoice(), "");
    
    std::string jsonStr = msg.toJson();
    ChoiceInput reconstructed = ChoiceInput::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getChoice(), "");
}

// Test integration with GenericMessage
TEST_F(ChoiceInputTest, ConversionFromGenericMessage) {
    json j;
    j["type"] = "CHOICE_INPUT";
    j["choice"] = "Spock";
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    EXPECT_EQ(generic.getType(), MessageType::CHOICE_INPUT);
    
    ChoiceInput msg = generic.toChoiceInput();
    EXPECT_EQ(msg.getChoice(), "Spock");
}
