#include <gtest/gtest.h>
#include "ChoicePrompt.h"
#include "GenericMessage.h"

using namespace networking;

class ChoicePromptTest : public ::testing::Test {
protected:
    std::vector<std::string> createSampleChoices() {
        return {"Rock", "Paper", "Scissors"};
    }
};

// Test creating a ChoicePrompt and converting it to JSON
TEST_F(ChoicePromptTest, ToJsonBasic) {
    auto choices = createSampleChoices();
    ChoicePrompt msg("Choose your weapon!", std::move(choices), 10);
    
    std::string json = msg.toJson();
    
    // Verify JSON contains expected fields
    EXPECT_NE(json.find("\"type\":\"CHOICE_PROMPT\""), std::string::npos);
    EXPECT_NE(json.find("\"prompt\":\"Choose your weapon!\""), std::string::npos);
    EXPECT_NE(json.find("\"Rock\""), std::string::npos);
    EXPECT_NE(json.find("\"Paper\""), std::string::npos);
    EXPECT_NE(json.find("\"Scissors\""), std::string::npos);
    EXPECT_NE(json.find("\"timeout\":10"), std::string::npos);
}

// Test parsing a valid ChoicePrompt JSON with timeout
TEST_F(ChoicePromptTest, FromJsonValidWithTimeout) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "prompt": "Select an option",
        "choices": ["Option1", "Option2", "Option3"],
        "timeout": 15
    })";
    
    ChoicePrompt msg = ChoicePrompt::fromJson(json);
    
    EXPECT_EQ(msg.getType(), MessageType::CHOICE_PROMPT);
    EXPECT_EQ(msg.getPrompt(), "Select an option");
    EXPECT_EQ(msg.getTimeout(), 15);
    
    const auto& choices = msg.getChoices();
    EXPECT_EQ(choices.size(), 3);
    EXPECT_EQ(choices[0], "Option1");
    EXPECT_EQ(choices[1], "Option2");
    EXPECT_EQ(choices[2], "Option3");
}

// Test parsing a valid ChoicePrompt JSON without timeout
TEST_F(ChoicePromptTest, FromJsonValidWithoutTimeout) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "prompt": "Make a choice",
        "choices": ["Yes", "No"]
    })";
    
    ChoicePrompt msg = ChoicePrompt::fromJson(json);
    
    EXPECT_EQ(msg.getType(), MessageType::CHOICE_PROMPT);
    EXPECT_EQ(msg.getPrompt(), "Make a choice");
    EXPECT_EQ(msg.getTimeout(), -1);
    EXPECT_EQ(msg.getChoices().size(), 2);
    EXPECT_EQ(msg.getChoices()[0], "Yes");
    EXPECT_EQ(msg.getChoices()[1], "No");
}

// Test round-trip serialization and deserialization with timeout
TEST_F(ChoicePromptTest, RoundTripSerializationWithTimeout) {
    auto originalChoices = createSampleChoices();
    ChoicePrompt original("Pick one", std::move(originalChoices), 5);
    
    std::string json = original.toJson();
    ChoicePrompt deserialized = ChoicePrompt::fromJson(json);
    
    EXPECT_EQ(original.getType(), deserialized.getType());
    EXPECT_EQ(original.getPrompt(), deserialized.getPrompt());
    EXPECT_EQ(original.getTimeout(), deserialized.getTimeout());
    
    const auto& origChoices = original.getChoices();
    const auto& deserChoices = deserialized.getChoices();
    
    EXPECT_EQ(origChoices.size(), deserChoices.size());
    for (size_t i = 0; i < origChoices.size(); ++i) {
        EXPECT_EQ(origChoices[i], deserChoices[i]);
    }
}

// Test round-trip serialization and deserialization without timeout
TEST_F(ChoicePromptTest, RoundTripSerializationWithoutTimeout) {
    auto originalChoices = createSampleChoices();
    ChoicePrompt original("Pick one!", std::move(originalChoices));
    
    std::string json = original.toJson();
    ChoicePrompt deserialized = ChoicePrompt::fromJson(json);
    
    EXPECT_EQ(original.getPrompt(), deserialized.getPrompt());
    EXPECT_EQ(original.getTimeout(), deserialized.getTimeout());
    EXPECT_EQ(-1, deserialized.getTimeout());
    
    const auto& origChoices = original.getChoices();
    const auto& deserChoices = deserialized.getChoices();
    
    EXPECT_EQ(origChoices.size(), deserChoices.size());
    for (size_t i = 0; i < origChoices.size(); ++i) {
        EXPECT_EQ(origChoices[i], deserChoices[i]);
    }
}

// Test empty choices array
TEST_F(ChoicePromptTest, EmptyChoicesArray) {
    std::vector<std::string> emptyChoices;
    ChoicePrompt msg("No options available", std::move(emptyChoices));
    
    std::string json = msg.toJson();
    ChoicePrompt deserialized = ChoicePrompt::fromJson(json);
    
    EXPECT_EQ(deserialized.getChoices().size(), 0);
}

// Test parsing with missing "prompt" field
TEST_F(ChoicePromptTest, FromJsonMissingPromptField) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "choices": ["A", "B"]
    })";
    
    EXPECT_THROW(
        ChoicePrompt::fromJson(json),
        MessageParseException
    );
}

// Test parsing with missing "choices" field
TEST_F(ChoicePromptTest, FromJsonMissingChoicesField) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "prompt": "Pick one"
    })";
    
    EXPECT_THROW(
        ChoicePrompt::fromJson(json),
        MessageParseException
    );
}

// Test parsing with invalid type
TEST_F(ChoicePromptTest, FromJsonWrongType) {
    std::string json = R"({
        "type": "TEXT_MESSAGE",
        "prompt": "test",
        "choices": []
    })";
    
    EXPECT_THROW(
        ChoicePrompt::fromJson(json),
        MessageParseException
    );
}

// Test parsing with non-array choices
TEST_F(ChoicePromptTest, FromJsonInvalidChoicesType) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "prompt": "Pick",
        "choices": "not_an_array"
    })";
    
    EXPECT_THROW(
        ChoicePrompt::fromJson(json),
        MessageParseException
    );
}

// Test parsing with non-string choice elements
TEST_F(ChoicePromptTest, FromJsonNonStringChoiceElements) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "prompt": "Pick",
        "choices": ["Valid", 123, "AlsoValid"]
    })";
    
    EXPECT_THROW(
        ChoicePrompt::fromJson(json),
        MessageParseException
    );
}

// Test parsing with non-string prompt
TEST_F(ChoicePromptTest, FromJsonNonStringPrompt) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "prompt": 12345,
        "choices": ["A", "B"]
    })";
    
    EXPECT_THROW(
        ChoicePrompt::fromJson(json),
        MessageParseException
    );
}

// Test generic message conversion to ChoicePrompt
TEST_F(ChoicePromptTest, GenericMessageConversion) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "prompt": "Convert test",
        "choices": ["Convert1", "Convert2"],
        "timeout": 20
    })";
    
    GenericMessage generic = GenericMessage::fromJson(json);
    EXPECT_EQ(generic.getType(), MessageType::CHOICE_PROMPT);
    
    ChoicePrompt specific = generic.toChoicePrompt();
    EXPECT_EQ(specific.getType(), MessageType::CHOICE_PROMPT);
    EXPECT_EQ(specific.getPrompt(), "Convert test");
    EXPECT_EQ(specific.getTimeout(), 20);
    EXPECT_EQ(specific.getChoices().size(), 2);
}

// Test generic message conversion to wrong type throws exception
TEST_F(ChoicePromptTest, GenericMessageWrongTypeConversion) {
    std::string json = R"({
        "type": "TEXT_MESSAGE",
        "message": "Hello"
    })";
    
    GenericMessage generic = GenericMessage::fromJson(json);
    
    EXPECT_THROW(
        generic.toChoicePrompt(),
        MessageTypeException
    );
}

// Test with single choice
TEST_F(ChoicePromptTest, SingleChoice) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "prompt": "Only one option",
        "choices": ["Accept"]
    })";
    
    ChoicePrompt msg = ChoicePrompt::fromJson(json);
    EXPECT_EQ(msg.getChoices().size(), 1);
    EXPECT_EQ(msg.getChoices()[0], "Accept");
}

// Test with many choices
TEST_F(ChoicePromptTest, ManyChoices) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "prompt": "Pick a number",
        "choices": ["1", "2", "3", "4", "5", "6", "7", "8", "9", "10"]
    })";
    
    ChoicePrompt msg = ChoicePrompt::fromJson(json);
    EXPECT_EQ(msg.getChoices().size(), 10);
    for (int i = 0; i < 10; ++i) {
        EXPECT_EQ(msg.getChoices()[i], std::to_string(i + 1));
    }
}

// Test with empty prompt string
TEST_F(ChoicePromptTest, EmptyPromptString) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "prompt": "",
        "choices": ["A", "B"]
    })";
    
    ChoicePrompt msg = ChoicePrompt::fromJson(json);
    EXPECT_EQ(msg.getPrompt(), "");
}

// Test with special characters in prompt and choices
TEST_F(ChoicePromptTest, SpecialCharacters) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "prompt": "Choose: \"A\" or 'B'? [Please decide]",
        "choices": ["Option: 1\n", "Option: 2\t", "Option (3) & more"]
    })";
    
    ChoicePrompt msg = ChoicePrompt::fromJson(json);
    EXPECT_EQ(msg.getPrompt(), "Choose: \"A\" or 'B'? [Please decide]");
    EXPECT_EQ(msg.getChoices()[0], "Option: 1\n");
    EXPECT_EQ(msg.getChoices()[1], "Option: 2\t");
    EXPECT_EQ(msg.getChoices()[2], "Option (3) & more");
}

// Test with zero timeout
TEST_F(ChoicePromptTest, ZeroTimeout) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "prompt": "Hurry!",
        "choices": ["Go"],
        "timeout": 0
    })";
    
    ChoicePrompt msg = ChoicePrompt::fromJson(json);
    EXPECT_EQ(msg.getTimeout(), 0);
}

// Test with large timeout
TEST_F(ChoicePromptTest, LargeTimeout) {
    std::string json = R"({
        "type": "CHOICE_PROMPT",
        "prompt": "Take your time",
        "choices": ["Think"],
        "timeout": 999999
    })";
    
    ChoicePrompt msg = ChoicePrompt::fromJson(json);
    EXPECT_EQ(msg.getTimeout(), 999999);
}
