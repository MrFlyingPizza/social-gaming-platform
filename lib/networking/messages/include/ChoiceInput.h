#pragma once

#include <string>
#include <string_view>

#include "Message.h"

namespace networking {

/**
 * ChoiceInput represents a client sending their choice selection to the server.
 * This is sent from client to server.
 *
 * JSON format:
 * {
 *   "type": "CHOICE_INPUT",
 *   "choice": "Rock"
 * }
 */
class ChoiceInput : public Message {
  public:
    ChoiceInput(std::string choice);

    static ChoiceInput fromJson(std::string_view json);

    std::string toJson() const override;

    MessageType getType() const override {
        return MessageType::CHOICE_INPUT;
    }

    const std::string& getChoice() const {
        return choice_;
    }

  private:
    std::string choice_;
};

}  // namespace networking
