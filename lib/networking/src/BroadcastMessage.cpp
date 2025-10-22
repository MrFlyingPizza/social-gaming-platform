#include "BroadcastMessage.h"
#include "GenericMessage.h"
#include <nlohmann/json.hpp>
#include <sstream>

using json = nlohmann::json;

namespace networking {

BroadcastMessage::BroadcastMessage(MessageSender sender, std::string message)
    : sender_(sender), message_(std::move(message)) {}

BroadcastMessage BroadcastMessage::fromJson(std::string_view jsonStr) {
    try {
        json j = json::parse(jsonStr);
        
        // Validate required fields
        if (!j.contains("type")) {
            throw MessageParseException("Missing required 'type' field");
        }
        if (!j.contains("sender")) {
            throw MessageParseException("Missing required 'sender' field");
        }
        if (!j.contains("message")) {
            throw MessageParseException("Missing required 'message' field");
        }
        
        // Parse sender
        MessageSender sender = MessageSender::UNKNOWN;
        if (j["sender"].is_string()) {
            sender = stringToMessageSender(j["sender"].get<std::string>());
        } else if (j["sender"].is_number_integer()) {
            int senderInt = j["sender"].get<int>();
            if (senderInt >= 0 && senderInt < static_cast<int>(MessageSender::UNKNOWN)) {
                sender = static_cast<MessageSender>(senderInt);
            }
        }
        
        if (sender == MessageSender::UNKNOWN) {
            throw MessageParseException("Invalid sender value");
        }
        
        // Parse message
        if (!j["message"].is_string()) {
            throw MessageParseException("'message' field must be a string");
        }
        std::string message = j["message"].get<std::string>();
        
        return BroadcastMessage(sender, std::move(message));
        
    } catch (const json::parse_error& e) {
        std::ostringstream oss;
        oss << "JSON parse error in BroadcastMessage: " << e.what();
        throw MessageParseException(oss.str());
    } catch (const json::type_error& e) {
        std::ostringstream oss;
        oss << "JSON type error in BroadcastMessage: " << e.what();
        throw MessageParseException(oss.str());
    }
}

std::string BroadcastMessage::toJson() const {
    json j;
    j["type"] = messageTypeToString(MessageType::BROADCAST);
    j["sender"] = messageSenderToString(sender_);
    j["message"] = message_;
    return j.dump();
}

}  // namespace networking