#include <gtest/gtest.h>
#include "TextInput.h"
#include "GenericMessage.h"
#include <nlohmann/json.hpp>

using namespace networking;
using json = nlohmann::json;

class TextInputTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

// Test constructor
TEST_F(TextInputTest, ConstructWithValidData) {
    TextInput msg("Hello, players!");
    
    EXPECT_EQ(msg.getType(), MessageType::TEXT_INPUT);
    EXPECT_EQ(msg.getText(), "Hello, players!");
}

// Test transforming to JSON
TEST_F(TextInputTest, ToJsonProducesValidJson) {
    TextInput msg("Some text input");
    std::string jsonStr = msg.toJson();
    
    json j = json::parse(jsonStr);
    EXPECT_EQ(j["type"].get<std::string>(), "TEXT_INPUT");
    EXPECT_EQ(j["text"].get<std::string>(), "Some text input");
}

// Test constructing from JSON with string type
TEST_F(TextInputTest, FromJsonWithStringFields) {
    json j;
    j["type"] = "TEXT_INPUT";
    j["text"] = "My input text";
    
    TextInput msg = TextInput::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::TEXT_INPUT);
    EXPECT_EQ(msg.getText(), "My input text");
}

// Test constructing from JSON with integer type
TEST_F(TextInputTest, FromJsonWithIntegerFields) {
    json j;
    j["type"] = static_cast<int>(MessageType::TEXT_INPUT);
    j["text"] = "Test message";
    
    TextInput msg = TextInput::fromJson(j.dump());
    
    EXPECT_EQ(msg.getType(), MessageType::TEXT_INPUT);
    EXPECT_EQ(msg.getText(), "Test message");
}

// Test both constructing and transforming to/from JSON
TEST_F(TextInputTest, RoundTripSerializationDeserialization) {
    TextInput original("Round trip test");
    std::string jsonStr = original.toJson();
    TextInput reconstructed = TextInput::fromJson(jsonStr);
    
    EXPECT_EQ(reconstructed.getType(), original.getType());
    EXPECT_EQ(reconstructed.getText(), original.getText());
}

// Test missing type field
TEST_F(TextInputTest, FromJsonMissingTypeThrows) {
    json j;
    j["text"] = "Test";
    
    EXPECT_THROW({
        TextInput::fromJson(j.dump());
    }, MessageParseException);
}

// Test missing text field
TEST_F(TextInputTest, FromJsonMissingTextThrows) {
    json j;
    j["type"] = "TEXT_INPUT";
    
    EXPECT_THROW({
        TextInput::fromJson(j.dump());
    }, MessageParseException);
}

// Test text field wrong type
TEST_F(TextInputTest, FromJsonTextNotStringThrows) {
    json j;
    j["type"] = "TEXT_INPUT";
    j["text"] = 42;
    
    EXPECT_THROW({
        TextInput::fromJson(j.dump());
    }, MessageParseException);
}

// Test empty text
TEST_F(TextInputTest, EmptyTextIsValid) {
    TextInput msg("");
    EXPECT_EQ(msg.getText(), "");
    
    std::string jsonStr = msg.toJson();
    TextInput reconstructed = TextInput::fromJson(jsonStr);
    EXPECT_EQ(reconstructed.getText(), "");
}

// Test integration with GenericMessage
TEST_F(TextInputTest, ConversionFromGenericMessage) {
    json j;
    j["type"] = "TEXT_INPUT";
    j["text"] = "Via generic";
    
    GenericMessage generic = GenericMessage::fromJson(j.dump());
    EXPECT_EQ(generic.getType(), MessageType::TEXT_INPUT);
    
    TextInput msg = generic.toTextInput();
    EXPECT_EQ(msg.getText(), "Via generic");
}
