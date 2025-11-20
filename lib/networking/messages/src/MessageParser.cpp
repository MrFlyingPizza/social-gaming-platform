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

size_t MessageParser::parseOptionalSizeT(const json& j, 
                                        const std::string& fieldName, 
                                        size_t defaultValue) {
    if (!j.contains(fieldName)) {
        return defaultValue;
    }
    
    if (!j[fieldName].is_number_integer()) {
        std::ostringstream oss;
        oss << "Field '" << fieldName << "' must be an integer";
        throw MessageParseException(oss.str());
    }
    
    int intValue = j[fieldName].get<int>();
    if (intValue < 0) {
        std::ostringstream oss;
        oss << "Field '" << fieldName << "' must be a non-negative integer";
        throw MessageParseException(oss.str());
    }
    
    return static_cast<size_t>(intValue);
}

size_t MessageParser::parseRequiredSizeT(const json& j, 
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
    
    int intValue = j[fieldName].get<int>();
    if (intValue < 0) {
        std::ostringstream oss;
        oss << "Field '" << fieldName << "' must be a non-negative integer";
        throw MessageParseException(oss.str());
    }
    
    return static_cast<size_t>(intValue);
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