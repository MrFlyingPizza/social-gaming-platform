#pragma once

#include <string>
#include <string_view>

#include "Message.h"

namespace networking {

/**
 * JoinGame represents a client request to join an existing game.
 * This is sent from client to server with a game ID.
 * gameId is a size_t field (that's how it's stored in game.h)
 *
 * JSON format:
 * {
 *   "type": "JOIN_GAME",
 *   "gameId": 123
 * }
 */
class JoinGame : public Message {
  public:
    JoinGame(size_t gameId);

    static JoinGame fromJson(std::string_view json);

    std::string toJson() const override;

    MessageType getType() const override {
        return MessageType::JOIN_GAME;
    }

    size_t getGameId() const {
        return gameId_;
    }

  private:
    size_t gameId_;
};

}  // namespace networking
