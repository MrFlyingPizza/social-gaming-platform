#include "GenericMessage.h"
#include "MessageStubs.h"
#include <nlohmann/json.hpp>
#include <sstream>

using json = nlohmann::json;

namespace networking {

// Helper function implementations for MessageType conversion
std::string messageTypeToString(MessageType type) {
    switch (type) {
        case MessageType::BROADCAST:     return "BROADCAST";
        case MessageType::SCORE:         return "SCORE";
        case MessageType::CHOICE_PROMPT: return "CHOICE_PROMPT";
        case MessageType::TEXT_PROMPT:   return "TEXT_PROMPT";
        case MessageType::RANGE_PROMPT:  return "RANGE_PROMPT";
        case MessageType::CHOICE_INPUT:  return "CHOICE_INPUT";
        case MessageType::TEXT_INPUT:    return "TEXT_INPUT";
        case MessageType::RANGE_INPUT:   return "RANGE_INPUT";
        case MessageType::UNKNOWN:       return "UNKNOWN";
        default:                         return "UNKNOWN";
    }
}

MessageType stringToMessageType(const std::string& str) {
    if (str == "BROADCAST")     return MessageType::BROADCAST;
    if (str == "SCORE")         return MessageType::SCORE;
    if (str == "CHOICE_PROMPT") return MessageType::CHOICE_PROMPT;
    if (str == "TEXT_PROMPT")   return MessageType::TEXT_PROMPT;
    if (str == "RANGE_PROMPT")  return MessageType::RANGE_PROMPT;
    if (str == "CHOICE_INPUT")  return MessageType::CHOICE_INPUT;
    if (str == "TEXT_INPUT")    return MessageType::TEXT_INPUT;
    if (str == "RANGE_INPUT")   return MessageType::RANGE_INPUT;
    return MessageType::UNKNOWN;
}

// Helper function implementations for MessageSender conversion
std::string messageSenderToString(MessageSender sender) {
    switch (sender) {
        case MessageSender::CLIENT:  return "CLIENT";
        case MessageSender::SERVER:  return "SERVER";
        case MessageSender::UNKNOWN: return "UNKNOWN";
        default:                     return "UNKNOWN";
    }
}

MessageSender stringToMessageSender(const std::string& str) {
    if (str == "CLIENT") return MessageSender::CLIENT;
    if (str == "SERVER") return MessageSender::SERVER;
    return MessageSender::UNKNOWN;
}

// GenericMessage implementation
GenericMessage GenericMessage::fromJson(std::string_view jsonStr) {
    try {
        // Parse the JSON string
        json j = json::parse(jsonStr);
        
        // Check for required "type" field
        if (!j.contains("type")) {
            throw MessageParseException("Missing required 'type' field in JSON message");
        }

        // Check for required "sender" field
        if (!j.contains("sender")) {
            throw MessageParseException("Missing required 'sender' field in JSON message");
        }
        
        // Get the type field (can be string or integer)
        MessageType type = MessageType::UNKNOWN;
        
        if (j["type"].is_string()) {
            std::string typeStr = j["type"].get<std::string>();
            type = stringToMessageType(typeStr);
        } else if (j["type"].is_number_integer()) {
            int typeInt = j["type"].get<int>();
            // Cast integer to MessageType enum
            if (typeInt >= 0 && typeInt < static_cast<int>(MessageType::UNKNOWN)) {
                type = static_cast<MessageType>(typeInt);
            }
        } else {
            throw MessageParseException("`type` field must be a string or integer");
        }
        
        if (type == MessageType::UNKNOWN) {
            throw MessageParseException("Unknown or invalid message type");
        }
        
        // Get the sender field (can be string or integer)
        MessageSender sender = MessageSender::UNKNOWN;
        
        if (j["sender"].is_string()) {
            std::string senderStr = j["sender"].get<std::string>();
            sender = stringToMessageSender(senderStr);
        } else if (j["sender"].is_number_integer()) {
            int senderInt = j["sender"].get<int>();
            // Cast integer to MessageSender enum
            if (senderInt >= 0 && senderInt < static_cast<int>(MessageSender::UNKNOWN)) {
                sender = static_cast<MessageSender>(senderInt);
            }
        } else {
            throw MessageParseException("`sender` field must be a string or integer");
        }
        
        if (sender == MessageSender::UNKNOWN) {
            throw MessageParseException("Unknown or invalid message sender");
        }

        // Store the original JSON string
        std::string rawJson(jsonStr);
        
        return GenericMessage(type, sender, std::move(rawJson));
        
    } catch (const json::parse_error& e) {
        std::ostringstream oss;
        oss << "JSON parse error: " << e.what();
        throw MessageParseException(oss.str());
    } catch (const json::type_error& e) {
        std::ostringstream oss;
        oss << "JSON type error: " << e.what();
        throw MessageParseException(oss.str());
    }
}

// Macro for type checking
#define CHECK_MESSAGE_TYPE(expectedType, methodName) \
    if (type_ != MessageType::expectedType) { \
        std::ostringstream oss; \
        oss << "Cannot convert message of type " << messageTypeToString(type_) \
            << " to " #expectedType " using " #methodName "()"; \
        throw MessageTypeException(oss.str()); \
    }

// Conversion methods
// These will be fully implemented once I have figured out the specific message classes
// For now, they perform type checking and will be completed when we implement the specific message types

BroadcastMessage GenericMessage::toBroadcastMessage() const {
    CHECK_MESSAGE_TYPE(BROADCAST, toBroadcastMessage);
    // Implement later when BroadcastMessage class exists
    // return BroadcastMessage::fromJson(rawJson_);
    throw std::runtime_error("BroadcastMessage not yet implemented");
}

ScoreMessage GenericMessage::toScoreMessage() const {
    CHECK_MESSAGE_TYPE(SCORE, toScoreMessage);
    // Implement later when ScoreMessage class exists
    // return ScoreMessage::fromJson(rawJson_);
    throw std::runtime_error("ScoreMessage not yet implemented");
}

ChoicePrompt GenericMessage::toChoicePrompt() const {
    CHECK_MESSAGE_TYPE(CHOICE_PROMPT, toChoicePrompt);
    // Implement later when ChoicePrompt class exists
    // return ChoicePrompt::fromJson(rawJson_);
    throw std::runtime_error("ChoicePrompt not yet implemented");
}

ChoiceInput GenericMessage::toChoiceInput() const {
    CHECK_MESSAGE_TYPE(CHOICE_INPUT, toChoiceInput);
    // Implement later when ChoiceInput class exists
    // return ChoiceInput::fromJson(rawJson_);
    throw std::runtime_error("ChoiceInput not yet implemented");
}

TextPrompt GenericMessage::toTextPrompt() const {
    CHECK_MESSAGE_TYPE(TEXT_PROMPT, toTextPrompt);
    // Implement later when TextPrompt class exists
    // return TextPrompt::fromJson(rawJson_);
    throw std::runtime_error("TextPrompt not yet implemented");
}

TextInput GenericMessage::toTextInput() const {
    CHECK_MESSAGE_TYPE(TEXT_INPUT, toTextInput);
    // Implement later when TextInput class exists
    // return TextInput::fromJson(rawJson_);
    throw std::runtime_error("TextInput not yet implemented");
}

RangePrompt GenericMessage::toRangePrompt() const {
    CHECK_MESSAGE_TYPE(RANGE_PROMPT, toRangePrompt);
    // Implement later when RangePrompt class exists
    // return RangePrompt::fromJson(rawJson_);
    throw std::runtime_error("RangePrompt not yet implemented");
}

RangeInput GenericMessage::toRangeInput() const {
    CHECK_MESSAGE_TYPE(RANGE_INPUT, toRangeInput);
    // Implement later when RangeInput class exists
    // return RangeInput::fromJson(rawJson_);
    throw std::runtime_error("RangeInput not yet implemented");
}

#undef CHECK_MESSAGE_TYPE

}  // namespace networking
