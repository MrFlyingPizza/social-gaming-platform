#include "GenericMessage.h"
#include "MessageParser.h"
#include <nlohmann/json.hpp>
#include <sstream>

using json = nlohmann::json;

namespace networking {

// Helper function implementations for MessageType conversion
std::string messageTypeToString(MessageType type) {
    switch (type) {
        case MessageType::BROADCAST:
            return "BROADCAST";
        case MessageType::SCORE:
            return "SCORE";
        case MessageType::CHOICE_PROMPT:
            return "CHOICE_PROMPT";
        case MessageType::TEXT_PROMPT:
            return "TEXT_PROMPT";
        case MessageType::RANGE_PROMPT:
            return "RANGE_PROMPT";
        case MessageType::CHOICE_INPUT:
            return "CHOICE_INPUT";
        case MessageType::TEXT_INPUT:
            return "TEXT_INPUT";
        case MessageType::RANGE_INPUT:
            return "RANGE_INPUT";
        case MessageType::CREATE_GAME:
            return "CREATE_GAME";
        case MessageType::JOIN_GAME:
            return "JOIN_GAME";
        case MessageType::JOINED_GAME:
            return "JOINED_GAME";
        case MessageType::UNKNOWN:
            return "UNKNOWN";
        default:
            return "UNKNOWN";
    }
}

MessageType stringToMessageType(const std::string& str) {
    if (str == "BROADCAST")
        return MessageType::BROADCAST;
    if (str == "SCORE")
        return MessageType::SCORE;
    if (str == "CHOICE_PROMPT")
        return MessageType::CHOICE_PROMPT;
    if (str == "TEXT_PROMPT")
        return MessageType::TEXT_PROMPT;
    if (str == "RANGE_PROMPT")
        return MessageType::RANGE_PROMPT;
    if (str == "CHOICE_INPUT")
        return MessageType::CHOICE_INPUT;
    if (str == "TEXT_INPUT")
        return MessageType::TEXT_INPUT;
    if (str == "RANGE_INPUT")
        return MessageType::RANGE_INPUT;
    if (str == "CREATE_GAME")
        return MessageType::CREATE_GAME;
    if (str == "JOIN_GAME")
        return MessageType::JOIN_GAME;
    if (str == "JOINED_GAME")
        return MessageType::JOINED_GAME;
    return MessageType::UNKNOWN;
}

// GenericMessage implementation
GenericMessage GenericMessage::fromJson(std::string_view jsonStr) {
    // Parse the JSON using MessageParser
    json j = MessageParser::validateAndParse(jsonStr);

    // Check for required "type" field
    MessageType type = MessageType::UNKNOWN;

    if (!j.contains("type")) {
        throw MessageParseException("Missing required 'type' field in JSON message");
    }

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
    
    // Store the original JSON string
    std::string rawJson(jsonStr);
    
    return GenericMessage(type, std::move(rawJson));
}

// Macro for type checking
#define CHECK_MESSAGE_TYPE(expectedType, methodName)                           \
    if (type_ != MessageType::expectedType) {                                  \
        std::ostringstream oss;                                                \
        oss << "Cannot convert message of type " << messageTypeToString(type_) \
            << " to " #expectedType " using " #methodName "()";                \
        throw MessageTypeException(oss.str());                                 \
    }

// Conversion methods
// These will be fully implemented once I have figured out the specific message classes
// For now, they perform type checking and will be completed when we implement the specific message
// types

BroadcastMessage GenericMessage::toBroadcastMessage() const {
    CHECK_MESSAGE_TYPE(BROADCAST, toBroadcastMessage);
    return BroadcastMessage::fromJson(rawJson_);
}

ScoreMessage GenericMessage::toScoreMessage() const {
    CHECK_MESSAGE_TYPE(SCORE, toScoreMessage);
    return ScoreMessage::fromJson(rawJson_);
}

ChoicePrompt GenericMessage::toChoicePrompt() const {
    CHECK_MESSAGE_TYPE(CHOICE_PROMPT, toChoicePrompt);
    return ChoicePrompt::fromJson(rawJson_);
}

ChoiceInput GenericMessage::toChoiceInput() const {
    CHECK_MESSAGE_TYPE(CHOICE_INPUT, toChoiceInput);
    return ChoiceInput::fromJson(rawJson_);
}

TextPrompt GenericMessage::toTextPrompt() const {
    CHECK_MESSAGE_TYPE(TEXT_PROMPT, toTextPrompt);
    return TextPrompt::fromJson(rawJson_);
}

TextInput GenericMessage::toTextInput() const {
    CHECK_MESSAGE_TYPE(TEXT_INPUT, toTextInput);
    return TextInput::fromJson(rawJson_);
}

RangePrompt GenericMessage::toRangePrompt() const {
    CHECK_MESSAGE_TYPE(RANGE_PROMPT, toRangePrompt);
    return RangePrompt::fromJson(rawJson_);
}

RangeInput GenericMessage::toRangeInput() const {
    CHECK_MESSAGE_TYPE(RANGE_INPUT, toRangeInput);
    return RangeInput::fromJson(rawJson_);
}

CreateGame GenericMessage::toCreateGame() const {
    CHECK_MESSAGE_TYPE(CREATE_GAME, toCreateGame);
    return CreateGame::fromJson(rawJson_);
}

JoinGame GenericMessage::toJoinGame() const {
    CHECK_MESSAGE_TYPE(JOIN_GAME, toJoinGame);
    return JoinGame::fromJson(rawJson_);
}

JoinedGame GenericMessage::toJoinedGame() const {
    CHECK_MESSAGE_TYPE(JOINED_GAME, toJoinedGame);
    return JoinedGame::fromJson(rawJson_);
}

#undef CHECK_MESSAGE_TYPE

}  // namespace networking
