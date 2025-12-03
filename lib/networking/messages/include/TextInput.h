#pragma once

#include <string>
#include <string_view>

#include "Message.h"

namespace networking {

/**
 * TextInput represents a client sending text input to the server.
 * This is sent from client to server.
 *
 * JSON format:
 * {
 *   "type": "TEXT_INPUT",
 *   "text": "Hello, world!"
 * }
 */
class TextInput : public Message {
  public:
    TextInput(std::string text);

    static TextInput fromJson(std::string_view json);

    std::string toJson() const override;

    MessageType getType() const override {
        return MessageType::TEXT_INPUT;
    }

    const std::string& getText() const {
        return text_;
    }

  private:
    std::string text_;
};

}  // namespace networking
