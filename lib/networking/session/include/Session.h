#pragma once

#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <expected>
#include <functional>
#include <memory>
#include <ostream>
#include <stdexcept>
#include <string_view>
#include <vector>

#include "SessionMessageParser.h"

namespace beast = boost::beast;
namespace net = boost::asio;
namespace ip = net::ip;
namespace http = beast::http;
namespace websocket = beast::websocket;

namespace networking::session {

class SessionError : public std::runtime_error {
  public:
    /**
     * Creates new session error with the error code and some message indicating the error
     */
    SessionError(const boost::system::error_code&, const std::string_view);
    /**
     * Create new session error with just a message.
     */
    SessionError(const std::string&);
};

class Session : public std::enable_shared_from_this<Session> {
    struct Message {
        struct Join {
            inline static const std::string PREFIX = "JOIN";
            const size_t gameId;
        };
        struct Create {
            inline static const std::string PREFIX = "CREATE";
        };
        struct Text {
            inline static const std::string PREFIX = "TEXT";
            const std::string content;
        };
    };

    /**
     * Governs session behaviour when receiving messages.
     */
    struct State {
        struct AwaitJoinOrCreate {
            struct MessageVisitor {
                void operator()(const Message::Join&) {

                };
                void operator()(const Message::Create&) {

                };
                void operator()(const auto&) {
                    throw SessionError("Unexpected message type when awaiting join or create.");
                };
            };
        };
        struct AwaitGameFile {};
    };

    struct StateVisitor {
        Session& session;
    };

    std::variant<State::AwaitJoinOrCreate, State::AwaitGameFile> state = State::AwaitJoinOrCreate{};

    websocket::stream<beast::tcp_stream> ws;
    beast::flat_buffer buffer;

    using Parser = SessionMessageParser<Message::Join, Message::Create, Message::Text>;

    Parser parser{
        {Message::Join::PREFIX,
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

             return Message::Join{result};
         }},
        {Message::Create::PREFIX, [](auto) { return Message::Create{}; }},
        {Message::Text::PREFIX, [](auto body) { return Message::Text{std::string(body)}; }},
    };

    bool isInitialMessage_;
    bool expectingBinaryData_;

    void handleInitialMessage(const std::string& message);
    void handleBinaryData(const std::string& data);
    void handleRegularMessage(const std::string& message);

  public:
    /**
     * A type that guarantees uniqueness of session IDs upon construction.
     */
    class Id {
        inline static size_t counter = 1;
        const size_t value;

      public:
        Id() : value(counter++) {}

        auto operator<=>(const Id&) const = default;

        friend std::ostream& operator<<(std::ostream& ostream, const Session::Id& id) {
            ostream << id.value;
            return ostream;
        }
    };

    const Id id;

    explicit Session(ip::tcp::socket&&);
    /**
     * Handshake and start reading messages
     */
    void start();
    /**
     * Accept WebSocket upgrade with existing HTTP request
     */
    void run(http::request<http::string_body> req);
    void onAccept(beast::error_code);
    void doRead();
    void onRead(beast::error_code, std::size_t);
    void onWrite(beast::error_code, std::size_t);
};

}  // namespace networking::session
