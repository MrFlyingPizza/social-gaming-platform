#include "JoinGame.h"
#include "MessageParser.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace networking {

JoinGame::JoinGame(size_t gameId)
    : gameId_(gameId) {}

JoinGame JoinGame::fromJson(std::string_view jsonStr) {
    // validate and parse if JSON is valid
    json j = MessageParser::validateAndParse(jsonStr);

    // check if type is correct
    MessageParser::parseAndValidateType(j, MessageType::JOIN_GAME);

    // parse mandatory `gameId` field
    size_t gameId = MessageParser::parseRequiredSizeT(j, "gameId");

    return JoinGame(gameId);
}

std::string JoinGame::toJson() const {
    json j;
    j["type"] = messageTypeToString(MessageType::JOIN_GAME);
    j["gameId"] = static_cast<int>(gameId_);
    return j.dump();
}

}  // namespace networking
