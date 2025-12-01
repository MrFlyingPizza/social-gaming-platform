#include "TextMessage.h"
#include "GenericMessage.h"
#include "MessageParser.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace networking {

TextMessage::TextMessage(std::string message)
    : message_(std::move(message)) {}

TextMessage TextMessage::fromJson(std::string_view jsonStr) {
    // validate and parse if JSON is parse-able
    json j = MessageParser::validateAndParse(jsonStr);

    // check if type is correct. No need to store it though
    MessageParser::parseAndValidateType(j, MessageType::TEXT_MESSAGE);

    // parse mandatory `message` field
    std::string message = MessageParser::parseRequiredString(j, "message");

    return TextMessage(std::move(message));
}

std::string TextMessage::toJson() const {
    json j;
    j["type"] = messageTypeToString(MessageType::TEXT_MESSAGE);
    j["message"] = message_;
    return j.dump();
}

}  // namespace networking
