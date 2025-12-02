#include <gtest/gtest.h>
#include "ScoreMessage.h"
#include "GenericMessage.h"

using namespace networking;

class ScoreMessageTest : public ::testing::Test {
protected:
    std::vector<PlayerScore> createSampleScores() {
        std::vector<PlayerScore> scores;
        scores.emplace_back(1, 100);
        scores.emplace_back(2, 85);
        scores.emplace_back(3, 92);
        return scores;
    }
};

// Test creating a ScoreMessage and converting it to JSON
TEST_F(ScoreMessageTest, ToJsonBasic) {
    auto scores = createSampleScores();
    ScoreMessage msg(std::move(scores));
    
    std::string json = msg.toJson();
    
    // Verify JSON contains expected fields
    EXPECT_NE(json.find("\"type\":\"SCORE\""), std::string::npos);
    EXPECT_NE(json.find("\"playerId\":1"), std::string::npos);
    EXPECT_NE(json.find("\"score\":100"), std::string::npos);
    EXPECT_NE(json.find("\"playerId\":2"), std::string::npos);
    EXPECT_NE(json.find("\"score\":85"), std::string::npos);
}

// Test parsing a valid ScoreMessage JSON
TEST_F(ScoreMessageTest, FromJsonValid) {
    std::string json = R"({
        "type": "SCORE",
        "scores": [
            {"playerId": 1, "score": 150},
            {"playerId": 2, "score": 120},
            {"playerId": 3, "score": 90}
        ]
    })";
    
    ScoreMessage msg = ScoreMessage::fromJson(json);
    
    EXPECT_EQ(msg.getType(), MessageType::SCORE);
    const auto& scores = msg.getScores();
    EXPECT_EQ(scores.size(), 3);
    EXPECT_EQ(scores[0].playerId, 1);
    EXPECT_EQ(scores[0].score, 150);
    EXPECT_EQ(scores[1].playerId, 2);
    EXPECT_EQ(scores[1].score, 120);
    EXPECT_EQ(scores[2].playerId, 3);
    EXPECT_EQ(scores[2].score, 90);
}

// Test round-trip serialization and deserialization
TEST_F(ScoreMessageTest, RoundTripSerialization) {
    auto originalScores = createSampleScores();
    ScoreMessage original(std::move(originalScores));
    
    std::string json = original.toJson();
    ScoreMessage deserialized = ScoreMessage::fromJson(json);
    
    EXPECT_EQ(original.getType(), deserialized.getType());
    const auto& origScores = original.getScores();
    const auto& deserScores = deserialized.getScores();
    
    EXPECT_EQ(origScores.size(), deserScores.size());
    for (size_t i = 0; i < origScores.size(); ++i) {
        EXPECT_EQ(origScores[i].playerId, deserScores[i].playerId);
        EXPECT_EQ(origScores[i].score, deserScores[i].score);
    }
}

// Test empty scores array
TEST_F(ScoreMessageTest, EmptyScoresArray) {
    std::vector<PlayerScore> emptyScores;
    ScoreMessage msg(std::move(emptyScores));
    
    std::string json = msg.toJson();
    ScoreMessage deserialized = ScoreMessage::fromJson(json);
    
    EXPECT_EQ(deserialized.getScores().size(), 0);
}

// Test parsing with missing "scores" field
TEST_F(ScoreMessageTest, FromJsonMissingScoresField) {
    std::string json = R"({"type": "SCORE"})";
    
    EXPECT_THROW(
        ScoreMessage::fromJson(json),
        MessageParseException
    );
}

// Test parsing with invalid type
TEST_F(ScoreMessageTest, FromJsonWrongType) {
    std::string json = R"({
        "type": "TEXT_MESSAGE",
        "scores": []
    })";
    
    EXPECT_THROW(
        ScoreMessage::fromJson(json),
        MessageParseException
    );
}

// Test parsing with non-array scores
TEST_F(ScoreMessageTest, FromJsonInvalidScoresType) {
    std::string json = R"({
        "type": "SCORE",
        "scores": "not_an_array"
    })";
    
    EXPECT_THROW(
        ScoreMessage::fromJson(json),
        MessageParseException
    );
}

// Test parsing with missing playerId field in score object
TEST_F(ScoreMessageTest, FromJsonMissingPlayerIdField) {
    std::string json = R"({
        "type": "SCORE",
        "scores": [
            {"score": 100}
        ]
    })";
    
    EXPECT_THROW(
        ScoreMessage::fromJson(json),
        MessageParseException
    );
}

// Test parsing with missing score field in score object
TEST_F(ScoreMessageTest, FromJsonMissingScoreField) {
    std::string json = R"({
        "type": "SCORE",
        "scores": [
            {"playerId": 1}
        ]
    })";
    
    EXPECT_THROW(
        ScoreMessage::fromJson(json),
        MessageParseException
    );
}

// Test generic message conversion to ScoerMessage
TEST_F(ScoreMessageTest, GenericMessageConversion) {
    std::string json = R"({
        "type": "SCORE",
        "scores": [
            {"playerId": 5, "score": 200}
        ]
    })";
    
    GenericMessage generic = GenericMessage::fromJson(json);
    EXPECT_EQ(generic.getType(), MessageType::SCORE);
    
    ScoreMessage specific = generic.toScoreMessage();
    EXPECT_EQ(specific.getType(), MessageType::SCORE);
    EXPECT_EQ(specific.getScores().size(), 1);
    EXPECT_EQ(specific.getScores()[0].playerId, 5);
    EXPECT_EQ(specific.getScores()[0].score, 200);
}

// Test generic message conversion to wrong type throws exception
TEST_F(ScoreMessageTest, GenericMessageWrongTypeConversion) {
    std::string json = R"({
        "type": "TEXT_MESSAGE",
        "message": "Hello"
    })";
    
    GenericMessage generic = GenericMessage::fromJson(json);
    
    EXPECT_THROW(
        generic.toScoreMessage(),
        MessageTypeException
    );
}

// Test with zero score
TEST_F(ScoreMessageTest, ZeroScore) {
    std::string json = R"({
        "type": "SCORE",
        "scores": [
            {"playerId": 1, "score": 0}
        ]
    })";
    
    ScoreMessage msg = ScoreMessage::fromJson(json);
    EXPECT_EQ(msg.getScores()[0].score, 0);
}

// Test with negative scores
TEST_F(ScoreMessageTest, NegativeScores) {
    std::string json = R"({
        "type": "SCORE",
        "scores": [
            {"playerId": 2, "score": -50}
        ]
    })";
    
    ScoreMessage msg = ScoreMessage::fromJson(json);
    EXPECT_EQ(msg.getScores()[0].score, -50);
}

// Test with large score values
TEST_F(ScoreMessageTest, LargeScoreValues) {
    std::string json = R"({
        "type": "SCORE",
        "scores": [
            {"playerId": 10, "score": 999999999}
        ]
    })";
    
    ScoreMessage msg = ScoreMessage::fromJson(json);
    EXPECT_EQ(msg.getScores()[0].score, 999999999);
}

// Test with multiple players with various scores
TEST_F(ScoreMessageTest, MultiplePlayersVariousScores) {
    std::string json = R"({
        "type": "SCORE",
        "scores": [
            {"playerId": 1, "score": 500},
            {"playerId": 2, "score": -25},
            {"playerId": 3, "score": 0},
            {"playerId": 100, "score": 1000000}
        ]
    })";
    
    ScoreMessage msg = ScoreMessage::fromJson(json);
    const auto& scores = msg.getScores();
    
    EXPECT_EQ(scores.size(), 4);
    EXPECT_EQ(scores[0].playerId, 1);
    EXPECT_EQ(scores[0].score, 500);
    EXPECT_EQ(scores[1].playerId, 2);
    EXPECT_EQ(scores[1].score, -25);
    EXPECT_EQ(scores[2].playerId, 3);
    EXPECT_EQ(scores[2].score, 0);
    EXPECT_EQ(scores[3].playerId, 100);
    EXPECT_EQ(scores[3].score, 1000000);
}
