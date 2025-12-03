#pragma once

#include <string>
#include <string_view>

#include "Message.h"

namespace networking {

/**
 * TextMessage represents a text message broadcast.
 *
 * JSON format:
 * {
 *   "type": "TEXT_MESSAGE",
 *   "message": "The broadcast text"
 * }
 */
class TextMessage : public Message {
  public:
    TextMessage(std::string message);

    /**
     * Parse a JSON string into a TextMessage
     * Throws MessageParseException if JSON is invalid or missing required fields
     */
    static TextMessage fromJson(std::string_view json);

    /**
     * Implements Message interface. Gives a JSON representation of the data structure
     */
    std::string toJson() const override;

    MessageType getType() const override {
        return MessageType::TEXT_MESSAGE;
    }

    /**
     * Get the broadcast message text
     */
    const std::string& getMessage() const {
        return message_;
    }

  private:
    std::string message_;
};

}  // namespace networking
