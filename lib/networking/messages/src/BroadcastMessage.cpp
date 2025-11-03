#include "BroadcastMessage.h"
#include "GenericMessage.h"
#include "MessageParser.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace networking {

BroadcastMessage::BroadcastMessage(MessageSender sender, std::string message)
    : sender_(sender), message_(std::move(message)) {}

BroadcastMessage BroadcastMessage::fromJson(std::string_view jsonStr) {
    // validate and parse if JSON is parse-able
    json j = MessageParser::validateAndParse(jsonStr);

    // check if type is correct. No need to store it though
    MessageParser::parseAndValidateType(j, MessageType::BROADCAST);

    // parse `sender`
    MessageSender sender = MessageParser::parseSender(j);

    // parse mandatory `message` field
    std::string message = MessageParser::parseRequiredString(j, "message");

    return BroadcastMessage(sender, std::move(message));
}

std::string BroadcastMessage::toJson() const {
    json j;
    j["type"] = messageTypeToString(MessageType::BROADCAST);
    j["sender"] = messageSenderToString(sender_);
    j["message"] = message_;
    return j.dump();
}

}  // namespace networking