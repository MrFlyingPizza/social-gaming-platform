#include "GenericMessage.h"
#include "Message.h"
#include "MessageStubs.h"
#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

using namespace networking;
using json = nlohmann::json;

class GenericMessageTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

// Test parsing a valid JSON message with string type and sender
TEST_F(GenericMessageTest, ParseValidJsonWithStringType) {
    json j;
    j["type"] = "BROADCAST";
    j["sender"] = "SERVER";
    j["message"] = "Hello, world!";
    
    std::string jsonStr = j.dump();
    
    GenericMessage msg = GenericMessage::fromJson(jsonStr);
    
    EXPECT_EQ(msg.getType(), MessageType::BROADCAST);
    EXPECT_EQ(msg.getSender(), MessageSender::SERVER);
    EXPECT_EQ(msg.getRawJson(), jsonStr);
}

// Test parsing a valid JSON message with integer type and sender
TEST_F(GenericMessageTest, ParseValidJsonWithIntegerType) {
    json j;
    j["type"] = static_cast<int>(MessageType::CHOICE_INPUT);
    j["sender"] = static_cast<int>(MessageSender::CLIENT);
    j["choice"] = "Rock";
    
    std::string jsonStr = j.dump();
    
    GenericMessage msg = GenericMessage::fromJson(jsonStr);
    
    EXPECT_EQ(msg.getType(), MessageType::CHOICE_INPUT);
    EXPECT_EQ(msg.getSender(), MessageSender::CLIENT);
    EXPECT_EQ(msg.getRawJson(), jsonStr);
}

// Test parsing all message types as strings
TEST_F(GenericMessageTest, ParseAllMessageTypeStrings) {
    std::vector<std::pair<std::string, MessageType>> types = {
        {"BROADCAST", MessageType::BROADCAST},
        {"SCORE", MessageType::SCORE},
        {"CHOICE_PROMPT", MessageType::CHOICE_PROMPT},
        {"TEXT_PROMPT", MessageType::TEXT_PROMPT},
        {"RANGE_PROMPT", MessageType::RANGE_PROMPT},
        {"CHOICE_INPUT", MessageType::CHOICE_INPUT},
        {"TEXT_INPUT", MessageType::TEXT_INPUT},
        {"RANGE_INPUT", MessageType::RANGE_INPUT}
    };
    
    for (const auto& [typeStr, expectedType] : types) {
        json j;
        j["type"] = typeStr;
        j["sender"] = "SERVER";
        std::string jsonStr = j.dump();
        
        GenericMessage msg = GenericMessage::fromJson(jsonStr);
        EXPECT_EQ(msg.getType(), expectedType) 
            << "Failed for type string: " << typeStr;
    }
}

// Test parsing all message types as integers
TEST_F(GenericMessageTest, ParseAllMessageTypeIntegers) {
    std::vector<MessageType> types = {
        MessageType::BROADCAST,
        MessageType::SCORE,
        MessageType::CHOICE_PROMPT,
        MessageType::TEXT_PROMPT,
        MessageType::RANGE_PROMPT,
        MessageType::CHOICE_INPUT,
        MessageType::TEXT_INPUT,
        MessageType::RANGE_INPUT
    };
    
    for (const auto& expectedType : types) {
        json j;
        j["type"] = static_cast<int>(expectedType);
        j["sender"] = static_cast<int>(MessageSender::SERVER);
        std::string jsonStr = j.dump();
        
        GenericMessage msg = GenericMessage::fromJson(jsonStr);
        EXPECT_EQ(msg.getType(), expectedType);
    }
}

// Test parsing all sender types as strings
TEST_F(GenericMessageTest, ParseAllSenderTypeStrings) {
    std::vector<std::pair<std::string, MessageSender>> senders = {
        {"CLIENT", MessageSender::CLIENT},
        {"SERVER", MessageSender::SERVER}
    };
    
    for (const auto& [senderStr, expectedSender] : senders) {
        json j;
        j["type"] = "BROADCAST";
        j["sender"] = senderStr;
        std::string jsonStr = j.dump();
        
        GenericMessage msg = GenericMessage::fromJson(jsonStr);
        EXPECT_EQ(msg.getSender(), expectedSender) 
            << "Failed for sender string: " << senderStr;
    }
}

// Test parsing all sender types as integers
TEST_F(GenericMessageTest, ParseAllSenderTypeIntegers) {
    std::vector<MessageSender> senders = {
        MessageSender::CLIENT,
        MessageSender::SERVER
    };
    
    for (const auto& expectedSender : senders) {
        json j;
        j["type"] = "BROADCAST";
        j["sender"] = static_cast<int>(expectedSender);
        std::string jsonStr = j.dump();
        
        GenericMessage msg = GenericMessage::fromJson(jsonStr);
        EXPECT_EQ(msg.getSender(), expectedSender);
    }
}

// Test parsing JSON without type field throws exception
TEST_F(GenericMessageTest, ParseJsonWithoutTypeThrows) {
    json j;
    j["sender"] = "SERVER";
    j["message"] = "Hello";
    std::string jsonStr = j.dump();
    
    EXPECT_THROW({
        GenericMessage::fromJson(jsonStr);
    }, MessageParseException);
}

// Test parsing JSON without sender field throws exception
TEST_F(GenericMessageTest, ParseJsonWithoutSenderThrows) {
    json j;
    j["type"] = "BROADCAST";
    j["message"] = "Hello";
    std::string jsonStr = j.dump();
    
    EXPECT_THROW({
        GenericMessage::fromJson(jsonStr);
    }, MessageParseException);
}

// Test parsing invalid JSON throws exception
TEST_F(GenericMessageTest, ParseInvalidJsonThrows) {
    std::string invalidJson = "{invalid json";
    
    EXPECT_THROW({
        GenericMessage::fromJson(invalidJson);
    }, MessageParseException);
}

// Test parsing unknown type string
TEST_F(GenericMessageTest, ParseUnknownTypeStringThrows) {
    json j;
    j["type"] = "INVALID_TYPE";
    j["sender"] = "SERVER";
    std::string jsonStr = j.dump();
    
    EXPECT_THROW({
        GenericMessage::fromJson(jsonStr);
    }, MessageParseException);
}

// Test parsing unknown sender string
TEST_F(GenericMessageTest, ParseUnknownSenderStringThrows) {
    json j;
    j["type"] = "BROADCAST";
    j["sender"] = "INVALID_SENDER";
    std::string jsonStr = j.dump();
    
    EXPECT_THROW({
        GenericMessage::fromJson(jsonStr);
    }, MessageParseException);
}

// Test parsing type field with wrong data type throws exception
TEST_F(GenericMessageTest, ParseTypeFieldWithWrongTypeThrows) {
    json j;
    j["type"] = true;  // boolean instead of string or int
    j["sender"] = "SERVER";
    std::string jsonStr = j.dump();
    
    EXPECT_THROW({
        GenericMessage::fromJson(jsonStr);
    }, MessageParseException);
}

// Test parsing sender field with wrong data type throws exception
TEST_F(GenericMessageTest, ParseSenderFieldWithWrongTypeThrows) {
    json j;
    j["type"] = "BROADCAST";
    j["sender"] = true;  // boolean instead of string or int
    std::string jsonStr = j.dump();
    
    EXPECT_THROW({
        GenericMessage::fromJson(jsonStr);
    }, MessageParseException);
}

// Test that type checking works for conversion methods
TEST_F(GenericMessageTest, ConversionToWrongTypeThrows) {
    json j;
    j["type"] = "BROADCAST";
    j["sender"] = "SERVER";
    std::string jsonStr = j.dump();
    
    GenericMessage msg = GenericMessage::fromJson(jsonStr);
    
    // Trying to convert BROADCAST to CHOICE_INPUT should throw
    EXPECT_THROW({
        msg.toChoiceInput();
    }, MessageTypeException);
}

// Test messageTypeToString helper function
TEST_F(GenericMessageTest, MessageTypeToStringConversion) {
    EXPECT_EQ(messageTypeToString(MessageType::BROADCAST), "BROADCAST");
    EXPECT_EQ(messageTypeToString(MessageType::SCORE), "SCORE");
    EXPECT_EQ(messageTypeToString(MessageType::CHOICE_PROMPT), "CHOICE_PROMPT");
    EXPECT_EQ(messageTypeToString(MessageType::TEXT_PROMPT), "TEXT_PROMPT");
    EXPECT_EQ(messageTypeToString(MessageType::RANGE_PROMPT), "RANGE_PROMPT");
    EXPECT_EQ(messageTypeToString(MessageType::CHOICE_INPUT), "CHOICE_INPUT");
    EXPECT_EQ(messageTypeToString(MessageType::TEXT_INPUT), "TEXT_INPUT");
    EXPECT_EQ(messageTypeToString(MessageType::RANGE_INPUT), "RANGE_INPUT");
    EXPECT_EQ(messageTypeToString(MessageType::UNKNOWN), "UNKNOWN");
}

// Test stringToMessageType helper function
TEST_F(GenericMessageTest, StringToMessageTypeConversion) {
    EXPECT_EQ(stringToMessageType("BROADCAST"), MessageType::BROADCAST);
    EXPECT_EQ(stringToMessageType("SCORE"), MessageType::SCORE);
    EXPECT_EQ(stringToMessageType("CHOICE_PROMPT"), MessageType::CHOICE_PROMPT);
    EXPECT_EQ(stringToMessageType("TEXT_PROMPT"), MessageType::TEXT_PROMPT);
    EXPECT_EQ(stringToMessageType("RANGE_PROMPT"), MessageType::RANGE_PROMPT);
    EXPECT_EQ(stringToMessageType("CHOICE_INPUT"), MessageType::CHOICE_INPUT);
    EXPECT_EQ(stringToMessageType("TEXT_INPUT"), MessageType::TEXT_INPUT);
    EXPECT_EQ(stringToMessageType("RANGE_INPUT"), MessageType::RANGE_INPUT);
    EXPECT_EQ(stringToMessageType("INVALID"), MessageType::UNKNOWN);
}

// Test messageSenderToString helper function
TEST_F(GenericMessageTest, MessageSenderToStringConversion) {
    EXPECT_EQ(messageSenderToString(MessageSender::CLIENT), "CLIENT");
    EXPECT_EQ(messageSenderToString(MessageSender::SERVER), "SERVER");
    EXPECT_EQ(messageSenderToString(MessageSender::UNKNOWN), "UNKNOWN");
}

// Test stringToMessageSender helper function
TEST_F(GenericMessageTest, StringToMessageSenderConversion) {
    EXPECT_EQ(stringToMessageSender("CLIENT"), MessageSender::CLIENT);
    EXPECT_EQ(stringToMessageSender("SERVER"), MessageSender::SERVER);
    EXPECT_EQ(stringToMessageSender("INVALID"), MessageSender::UNKNOWN);
}

// Test raw JSON attribute
TEST_F(GenericMessageTest, RawJsonPreservation) {
    json j;
    j["type"] = "BROADCAST";
    j["sender"] = "SERVER";
    j["message"] = "Test message";
    j["timestamp"] = 123456789;
    
    std::string jsonStr = j.dump();
    
    GenericMessage msg = GenericMessage::fromJson(jsonStr);
    
    // Raw JSON should be the exact same
    EXPECT_EQ(msg.getRawJson(), jsonStr);
    
    // Parse the raw JSON again to verify it's valid
    json parsed = json::parse(msg.getRawJson());
    EXPECT_EQ(parsed["message"], "Test message");
    EXPECT_EQ(parsed["sender"], "SERVER");
    EXPECT_EQ(parsed["timestamp"], 123456789);
}

// Test empty JSON string
TEST_F(GenericMessageTest, ParseEmptyJsonThrows) {
    std::string emptyJson = "";
    
    EXPECT_THROW({
        GenericMessage::fromJson(emptyJson);
    }, MessageParseException);
}

// Test JSON with extra fields (should still work)
TEST_F(GenericMessageTest, ParseJsonWithExtraFields) {
    json j;
    j["type"] = "TEXT_INPUT";
    j["sender"] = "CLIENT";
    j["text"] = "Hello";
    j["userId"] = 42;
    j["extraField"] = "should be ignored at this stage";
    
    std::string jsonStr = j.dump();
    
    GenericMessage msg = GenericMessage::fromJson(jsonStr);
    
    EXPECT_EQ(msg.getType(), MessageType::TEXT_INPUT);
    EXPECT_EQ(msg.getRawJson(), jsonStr);
}
