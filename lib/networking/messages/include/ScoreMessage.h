#ifndef NETWORKING_SCORE_MESSAGE_H
#define NETWORKING_SCORE_MESSAGE_H

#include "Message.h"
#include <string>
#include <string_view>
#include <vector>

namespace networking {


// An individual player's score entry

struct PlayerScore {
    int playerId;
    int score;

    PlayerScore(int id, int s) : playerId(id), score(s) {}
};

/**
 * ScoreMessage is a list of scores sent from server to client(s).
 * 
 * JSON format:
 * {
 *   "type": "SCORE",
 *   "scores": [
 *     { "playerId": 1, "score": 100 },
 *     { "playerId": 2, "score": 85 },
 *     ...
 *   ]
 * }
 */
class ScoreMessage : public Message {
public:
    ScoreMessage(std::vector<PlayerScore> scores);
    
    static ScoreMessage fromJson(std::string_view json);
    
    std::string toJson() const override;
    
    MessageType getType() const override { return MessageType::SCORE; }
    
    const std::vector<PlayerScore>& getScores() const { return scores_; }

private:
    std::vector<PlayerScore> scores_;
};

}  // namespace networking

#endif  // NETWORKING_SCORE_MESSAGE_H
