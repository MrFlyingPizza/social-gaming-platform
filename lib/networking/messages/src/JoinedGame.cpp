#include "JoinedGame.h"
#include "MessageParser.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace networking {

JoinedGame::JoinedGame(size_t gameId)
    : gameId_(gameId) {}

JoinedGame JoinedGame::fromJson(std::string_view jsonStr) {
    // validate and parse if JSON is valid
    json j = MessageParser::validateAndParse(jsonStr);

    // check if type is correct
    MessageParser::parseAndValidateType(j, MessageType::JOINED_GAME);

    // parse mandatory `gameId` field
    size_t gameId = MessageParser::parseRequiredSizeT(j, "gameId");

    return JoinedGame(gameId);
}

std::string JoinedGame::toJson() const {
    json j;
    j["type"] = messageTypeToString(MessageType::JOINED_GAME);
    j["gameId"] = static_cast<int>(gameId_);
    return j.dump();
}

}  // namespace networking
