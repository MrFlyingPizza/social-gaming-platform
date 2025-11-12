#include "ScoreMessage.h"
#include "GenericMessage.h"
#include "MessageParser.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace networking {

ScoreMessage::ScoreMessage(std::vector<PlayerScore> scores)
    : scores_(std::move(scores)) {}

ScoreMessage ScoreMessage::fromJson(std::string_view jsonStr) {
    // validate and parse if JSON is parse-able
    json j = MessageParser::validateAndParse(jsonStr);

    // check if type is correct. No need to store it though
    MessageParser::parseAndValidateType(j, MessageType::SCORE);

    // parse mandatory `scores` array field
    std::vector<PlayerScore> scores;
    json scoresArray = MessageParser::parseRequiredArray(j, "scores");
    
    for (const auto& scoreObj : scoresArray) {
        int playerId = MessageParser::parseRequiredInt(scoreObj, "playerId");
        int score = MessageParser::parseRequiredInt(scoreObj, "score");
        scores.emplace_back(playerId, score);
    }

    return ScoreMessage(std::move(scores));
}

std::string ScoreMessage::toJson() const {
    json j;
    j["type"] = messageTypeToString(MessageType::SCORE);
    
    json scoresArray = json::array();
    for (const auto& playerScore : scores_) {
        json scoreObj;
        scoreObj["playerId"] = playerScore.playerId;
        scoreObj["score"] = playerScore.score;
        scoresArray.push_back(scoreObj);
    }
    j["scores"] = scoresArray;
    
    return j.dump();
}

}  // namespace networking
