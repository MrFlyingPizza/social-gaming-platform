#include "MessageParser.h"
#include <sstream>

using json = nlohmann::json;

namespace networking {

MessageType MessageParser::parseAndValidateType(const json& j, MessageType expectedType) {
    if (!j.contains("type")) {
        throw MessageParseException("Missing required 'type' field");
    }
    
    MessageType type = MessageType::UNKNOWN;
    
    if (j["type"].is_string()) {
        std::string typeStr = j["type"].get<std::string>();
        type = stringToMessageType(typeStr);
    } else if (j["type"].is_number_integer()) {
        int typeInt = j["type"].get<int>();
        if (typeInt >= 0 && typeInt < static_cast<int>(MessageType::UNKNOWN)) {
            type = static_cast<MessageType>(typeInt);
        }
    } else {
        throw MessageParseException("'type' field must be a string or integer");
    }
    
    if (type == MessageType::UNKNOWN) {
        throw MessageParseException("Unknown or invalid message type");
    }
    
    if (type != expectedType) {
        std::ostringstream oss;
        oss << "Expected message type " << messageTypeToString(expectedType)
            << " but got " << messageTypeToString(type);
        throw MessageParseException(oss.str());
    }
    
    return type;
}

// MessageSender MessageParser::parseSender(const json& j) {
//     if (!j.contains("sender")) {
//         throw MessageParseException("Missing required 'sender' field");
//     }
//     
//     MessageSender sender = MessageSender::UNKNOWN;
//     
//     if (j["sender"].is_string()) {
//         std::string senderStr = j["sender"].get<std::string>();
//         sender = stringToMessageSender(senderStr);
//     } else if (j["sender"].is_number_integer()) {
//         int senderInt = j["sender"].get<int>();
//         if (senderInt >= 0 && senderInt < static_cast<int>(MessageSender::UNKNOWN)) {
//             sender = static_cast<MessageSender>(senderInt);
//         }
//     } else {
//         throw MessageParseException("'sender' field must be a string or integer");
//     }
//     
//     if (sender == MessageSender::UNKNOWN) {
//         throw MessageParseException("Unknown or invalid message sender");
//     }
//     
//     return sender;
// }

std::string MessageParser::parseOptionalString(const json& j, 
                                              const std::string& fieldName, 
                                              const std::string& defaultValue) {
    if (!j.contains(fieldName)) {
        return defaultValue;
    }
    
    if (!j[fieldName].is_string()) {
        std::ostringstream oss;
        oss << "Field '" << fieldName << "' must be a string";
        throw MessageParseException(oss.str());
    }
    
    return j[fieldName].get<std::string>();
}

std::string MessageParser::parseRequiredString(const json& j, 
                                              const std::string& fieldName) {
    if (!j.contains(fieldName)) {
        std::ostringstream oss;
        oss << "Missing required '" << fieldName << "' field";
        throw MessageParseException(oss.str());
    }
    
    if (!j[fieldName].is_string()) {
        std::ostringstream oss;
        oss << "Field '" << fieldName << "' must be a string";
        throw MessageParseException(oss.str());
    }
    
    return j[fieldName].get<std::string>();
}

int MessageParser::parseOptionalInt(const json& j, 
                                    const std::string& fieldName, 
                                    int defaultValue) {
    if (!j.contains(fieldName)) {
        return defaultValue;
    }
    
    if (!j[fieldName].is_number_integer()) {
        std::ostringstream oss;
        oss << "Field '" << fieldName << "' must be an integer";
        throw MessageParseException(oss.str());
    }
    
    return j[fieldName].get<int>();
}

int MessageParser::parseRequiredInt(const json& j, 
                                   const std::string& fieldName) {
    if (!j.contains(fieldName)) {
        std::ostringstream oss;
        oss << "Missing required '" << fieldName << "' field";
        throw MessageParseException(oss.str());
    }
    
    if (!j[fieldName].is_number_integer()) {
        std::ostringstream oss;
        oss << "Field '" << fieldName << "' must be an integer";
        throw MessageParseException(oss.str());
    }
    
    return j[fieldName].get<int>();
}

bool MessageParser::parseOptionalBool(const json& j, 
                                     const std::string& fieldName, 
                                     bool defaultValue) {
    if (!j.contains(fieldName)) {
        return defaultValue;
    }
    
    if (!j[fieldName].is_boolean()) {
        std::ostringstream oss;
        oss << "Field '" << fieldName << "' must be a boolean";
        throw MessageParseException(oss.str());
    }
    
    return j[fieldName].get<bool>();
}

bool MessageParser::parseRequiredBool(const json& j, 
                                     const std::string& fieldName) {
    if (!j.contains(fieldName)) {
        std::ostringstream oss;
        oss << "Missing required '" << fieldName << "' field";
        throw MessageParseException(oss.str());
    }
    
    if (!j[fieldName].is_boolean()) {
        std::ostringstream oss;
        oss << "Field '" << fieldName << "' must be a boolean";
        throw MessageParseException(oss.str());
    }
    
    return j[fieldName].get<bool>();
}

json MessageParser::parseRequiredArray(const json& j, 
                                      const std::string& fieldName) {
    if (!j.contains(fieldName)) {
        std::ostringstream oss;
        oss << "Missing required '" << fieldName << "' field";
        throw MessageParseException(oss.str());
    }
    
    if (!j[fieldName].is_array()) {
        std::ostringstream oss;
        oss << "Field '" << fieldName << "' must be an array";
        throw MessageParseException(oss.str());
    }
    
    return j[fieldName];
}

json MessageParser::validateAndParse(std::string_view jsonStr) {
    try {
        return json::parse(jsonStr);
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

}  // namespace networking