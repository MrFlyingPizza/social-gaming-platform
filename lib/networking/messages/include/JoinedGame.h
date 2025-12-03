#pragma once

#include <string>
#include <string_view>

#include "Message.h"

namespace networking {

/**
 * JoinedGame represents a server response confirming that a client has joined or created a game.
 * Creating a game should automatically join it as well.
 * This is sent from server to client.
 * gameId is a size_t field, as specified by game.h
 *
 * JSON format:
 * {
 *   "type": "JOINED_GAME",
 *   "gameId": 123
 * }
 */
class JoinedGame : public Message {
  public:
    JoinedGame(size_t gameId);

    static JoinedGame fromJson(std::string_view json);

    std::string toJson() const override;

    MessageType getType() const override {
        return MessageType::JOINED_GAME;
    }

    size_t getGameId() const {
        return gameId_;
    }

  private:
    size_t gameId_;
};

}  // namespace networking
