#pragma once

#include <nlohmann/json.hpp>
#include <string>
#include <sstream>
#include "Message.h"

namespace networking {

/**
 * Trait class for checking JSON field types.
 * Provides a checkType() function that verifies if a JSON field has the correct type for T.
 * The checkType() function assumes that the field exists, so prior checks must be done before calling.
 * Specializations exist for int, size_t, bool, and std::string.
 * Add more specializations as needed when new types arrives.
 */
template<typename T>
struct JsonTypeChecker {
    /**
     * Check if the JSON field is of the correct type for T.
     * Throws MessageParseException if the type is incorrect.
     */
    static void checkType(const nlohmann::json& j, const std::string& fieldName);
};

/**
 * Specialization for int
 */
template<>
struct JsonTypeChecker<int> {
    static void checkType(const nlohmann::json& j, const std::string& fieldName) {
        if (!j[fieldName].is_number_integer()) {
            std::ostringstream oss;
            oss << "Field '" << fieldName << "' must be an integer";
            throw MessageParseException(oss.str());
        }
    }
};

/**
 * Specialization for size_t
 * Here, size_t is basiacally treated as a non-negative int. Because I don't know
 * if nlohmann::json can actually hold size_t values. So do note that size_t
 * can't reach it's actual value. It'll only reach up to INT_MAX. It's fine for
 * our purposes (we're using size_t for id)
 */
template<>
struct JsonTypeChecker<size_t> {
    static void checkType(const nlohmann::json& j, const std::string& fieldName) {
        if (!j[fieldName].is_number_integer()) {
            std::ostringstream oss;
            oss << "Field '" << fieldName << "' must be an integer";
            throw MessageParseException(oss.str());
        }
        
        // Check for negative values
        int intValue = j[fieldName].get<int>();
        if (intValue < 0) {
            std::ostringstream oss;
            oss << "Field '" << fieldName << "' must be a non-negative integer";
            throw MessageParseException(oss.str());
        }
    }
};

/**
 * Specialization for bool
 */
template<>
struct JsonTypeChecker<bool> {
    static void checkType(const nlohmann::json& j, const std::string& fieldName) {
        if (!j[fieldName].is_boolean()) {
            std::ostringstream oss;
            oss << "Field '" << fieldName << "' must be a boolean";
            throw MessageParseException(oss.str());
        }
    }
};

/**
 * Specialization for std::string
 */
template<>
struct JsonTypeChecker<std::string> {
    static void checkType(const nlohmann::json& j, const std::string& fieldName) {
        if (!j[fieldName].is_string()) {
            std::ostringstream oss;
            oss << "Field '" << fieldName << "' must be a string";
            throw MessageParseException(oss.str());
        }
    }
};

}  // namespace networking
