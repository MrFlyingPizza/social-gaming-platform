#include "CreateGame.h"

#include <nlohmann/json.hpp>

#include "MessageParser.h"

using json = nlohmann::json;

namespace networking {

CreateGame::CreateGame() {}

CreateGame CreateGame::fromJson(std::string_view jsonStr) {
    // validate and parse if JSON is parse-able
    json j = MessageParser::validateAndParse(jsonStr);

    // check if type is correct
    MessageParser::parseAndValidateType(j, MessageType::CREATE_GAME);

    return CreateGame();
}

std::string CreateGame::toJson() const {
    json j;
    j["type"] = messageTypeToString(MessageType::CREATE_GAME);
    return j.dump();
}

}  // namespace networking
