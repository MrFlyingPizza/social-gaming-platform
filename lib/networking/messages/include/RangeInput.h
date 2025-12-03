#pragma once

#include <string_view>

#include "Message.h"

namespace networking {

/**
 * RangeInput represents a client sending a selected number from a range to the server.
 * This is sent from client to server.
 *
 * JSON format:
 * {
 *   "type": "RANGE_INPUT",
 *   "value": 5
 * }
 */
class RangeInput : public Message {
  public:
    RangeInput(int value);

    static RangeInput fromJson(std::string_view json);

    std::string toJson() const override;

    MessageType getType() const override {
        return MessageType::RANGE_INPUT;
    }

    int getValue() const {
        return value_;
    }

  private:
    int value_;
};

}  // namespace networking
