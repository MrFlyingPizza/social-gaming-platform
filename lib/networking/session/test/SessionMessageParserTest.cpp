#include <gtest/gtest.h>

#include <format>

#include "SessionMessageParser.h"

using namespace networking::session;

struct EmptyMessage {
    inline static const std::string PREFIX = "M1";
};
struct NumberMessage {
    inline static const std::string PREFIX = "M2";
    const size_t number;
};
struct TextMessage {
    inline static const std::string PREFIX = "M3";
    const std::string content;
};

using Parser = SessionMessageParser<EmptyMessage, NumberMessage, TextMessage>;

class SessionMessageParserTest : public ::testing::Test {
  protected:
    Parser parser{
        {EmptyMessage::PREFIX, [](auto) { return EmptyMessage{}; }},
        {NumberMessage::PREFIX,
         [](auto body) -> Parser::Result {
             size_t pos = 0;
             size_t result;
             try {
                 result = std::stoul(std::string(body), &pos);
                 if (pos < body.length()) {
                     return std::unexpected(Parser::Error{"Body does not contain only a number."});
                 }
             } catch (const std::invalid_argument& ex) {
                 return std::unexpected(Parser::Error{"Body is not a valid number."});
             } catch (const std::out_of_range& ex) {
                 return std::unexpected(Parser::Error{"The number in the body is is too big."});
             }

             return NumberMessage{result};
         }},
        {TextMessage::PREFIX, [](auto body) { return TextMessage{std::string(body)}; }},
    };
};

TEST_F(SessionMessageParserTest, ParseEmptyMessage) {
    std::string message = std::format("{} ", EmptyMessage::PREFIX);
    Parser::Result result = parser.parse(message);
    ASSERT_TRUE(result.has_value()) << "Parsing failed: " << result.error().reason;
    EXPECT_TRUE(std::holds_alternative<EmptyMessage>(*result)) << "Wrong type.";
};

TEST_F(SessionMessageParserTest, ParseNumberMessage) {
    const size_t number = 1234566778;
    std::string message = std::format("{} {}", NumberMessage::PREFIX, number);
    Parser::Result result = parser.parse(message);
    ASSERT_TRUE(result.has_value()) << "Parsing failed: " << result.error().reason;
    EXPECT_TRUE(std::holds_alternative<NumberMessage>(*result)) << "Wrong type.";
    const auto& resultMessage = std::get<NumberMessage>(*result);
    ASSERT_EQ(resultMessage.number, number) << "The parsed number is incorrect.";
};

TEST_F(SessionMessageParserTest, ParseTextMessage) {
    std::string text = "expected text";
    std::string message = std::format("{} {}", TextMessage::PREFIX, text);
    Parser::Result result = parser.parse(message);
    ASSERT_TRUE(result.has_value()) << "Parsing failed: " << result.error().reason;
    EXPECT_TRUE(std::holds_alternative<TextMessage>(*result)) << "Wrong type.";
    const auto& resultMessage = std::get<TextMessage>(*result);
    ASSERT_EQ(resultMessage.content, text) << "The parsed text is incorrect.";
}