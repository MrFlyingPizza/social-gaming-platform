#pragma once

#include "Message.h"
#include "GenericMessage.h"
#include "JsonTypeChecker.h"
#include <nlohmann/json.hpp>
#include <string>
#include <string_view>

namespace networking {

/**
 * Helper class for parsing common message fields like `sender` and `type`. It also has 
 * ready made methods to parse other fields given the field name and calling the 
 * correct parsing function
 */
class MessageParser {
public:
    /**
     * Parse and validate the "type" field from JSON.
     * Throws MessageParseException if field is missing or invalid.
     */
    static MessageType parseAndValidateType(const nlohmann::json& j, MessageType expectedType);
    
    /**
     * Parse an optional string field from JSON.
     * Returns default value ("") if field is missing.
     * Throws MessageParseException if field exists but is not a string.
     */
    static std::string parseOptionalString(const nlohmann::json& j, 
                                          const std::string& fieldName, 
                                          const std::string& defaultValue = "");
    
    /**
     * Parse a required string field from JSON.
     * Throws MessageParseException if field is missing or not a string.
     */
    static std::string parseRequiredString(const nlohmann::json& j, 
                                          const std::string& fieldName);
    
    /**
     * Parse an optional integer field from JSON.
     * Returns default value if field is missing.
     * Throws MessageParseException if field exists but is not an integer.
     */
    static int parseOptionalInt(const nlohmann::json& j, 
                               const std::string& fieldName, 
                               int defaultValue = 0);
    
    /**
     * Parse a required integer field from JSON.
     * Throws MessageParseException if field is missing or not an integer.
     */
    static int parseRequiredInt(const nlohmann::json& j, 
                               const std::string& fieldName);
    
    /**
     * Parse an optional size_t field from JSON.
     * Returns default value if field is missing.
     * Throws MessageParseException if field exists but is not an integer.
     */
    static size_t parseOptionalSizeT(const nlohmann::json& j, 
                                    const std::string& fieldName, 
                                    size_t defaultValue = 0);
    
    /**
     * Parse a required size_t field from JSON.
     * Throws MessageParseException if field is missing or not an integer.
     */
    static size_t parseRequiredSizeT(const nlohmann::json& j, 
                                    const std::string& fieldName);
    
    /**
     * Parse an optional boolean field from JSON.
     * Returns default value if field is missing.
     * Throws MessageParseException if field exists but is not a boolean.
     */
    static bool parseOptionalBool(const nlohmann::json& j, 
                                 const std::string& fieldName, 
                                 bool defaultValue = false);
    
    /**
     * Parse a required boolean field from JSON.
     * Throws MessageParseException if field is missing or not a boolean.
     */
    static bool parseRequiredBool(const nlohmann::json& j, 
                                 const std::string& fieldName);
    
    /**
     * Parse a required array field from JSON.
     * Throws MessageParseException if field is missing or not an array.
     */
    static nlohmann::json parseRequiredArray(const nlohmann::json& j, 
                                            const std::string& fieldName);
    
    /**
     * Validate that JSON string can be parsed.
     * Returns the parsed JSON object.
     * Throws MessageParseException if parsing fails.
     */
    static nlohmann::json validateAndParse(std::string_view jsonStr);
    
    /**
     * Template method to parse a required field of any type from JSON.
     * Throws MessageParseException if field is missing or has wrong type.
     * Uses JsonTypeChecker<T> to validate the field type.
     */
    template<typename T>
    static T parseRequired(const nlohmann::json& j, const std::string& fieldName) {
        if (!j.contains(fieldName)) {
            std::ostringstream oss;
            oss << "Missing required '" << fieldName << "' field";
            throw MessageParseException(oss.str());
        }
        
        // Use type checker to validate the field type
        JsonTypeChecker<T>::checkType(j, fieldName);
        
        return j[fieldName].get<T>();
    }
    
    /**
     * Template method to parse an optional field of any type from JSON.
     * Returns default value if field is missing.
     * Throws MessageParseException if field exists but has wrong type.
     * Uses JsonTypeChecker<T> to validate the field type.
     */
    template<typename T>
    static T parseOptional(const nlohmann::json& j, 
                          const std::string& fieldName, 
                          const T& defaultValue) {
        if (!j.contains(fieldName)) {
            return defaultValue;
        }
        
        // Use type checker to validate the field type
        JsonTypeChecker<T>::checkType(j, fieldName);
        
        return j[fieldName].get<T>();
    }
};

}  // namespace networking