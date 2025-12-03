#pragma once

#include <string_view>

#include "Message.h"

namespace networking {

/**
 * CreateGame represents a client request to create a new game.
 * This is sent from client to server with no additional data.
 *
 * JSON format:
 * {
 *   "type": "CREATE_GAME"
 * }
 */
class CreateGame : public Message {
  public:
    CreateGame();

    static CreateGame fromJson(std::string_view json);

    std::string toJson() const override;

    MessageType getType() const override {
        return MessageType::CREATE_GAME;
    }
};

}  // namespace networking
