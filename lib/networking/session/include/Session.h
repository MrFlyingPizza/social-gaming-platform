#pragma once

#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <iostream>
#include <memory>
#include <nlohmann/json.hpp>
#include <optional>
#include <variant>

#include "GenericMessage.h"
#include "Message.h"
#include "MessageParser.h"
#include "Parser/Parse.h"

namespace beast = boost::beast;
namespace net = boost::asio;
namespace ip = net::ip;
namespace http = beast::http;
namespace websocket = beast::websocket;

namespace networking::session {

class SessionError : public std::runtime_error {
  public:
    /**
     * Creates new session error with the error code and some message indidcating the error
     */
    SessionError(const boost::system::error_code&, const std::string_view);
    /**
     * Create new session error with just a message.
     */
    SessionError(const std::string&);
};

class Session : public std::enable_shared_from_this<Session> {
  public:
    /**
     * A type that guarantees uniqueness of session IDs upon construction.
     */
    class Id {
        inline static size_t counter = 1;

      public:
        const size_t value;

        Id() : value(counter++) {}

        auto operator<=>(const Id&) const = default;

        friend std::ostream& operator<<(std::ostream& ostream, const Session::Id& id) {
            ostream << id.value;
            return ostream;
        }
    };

    struct InGame;
    struct AwaitCreateOrJoin;
    struct AwaitCreationFile;

    using State = std::variant<AwaitCreateOrJoin, AwaitCreationFile, InGame>;

    using Response = std::variant<JoinedGame, TextMessage>;

    using Result = std::pair<std::optional<State>, std::optional<Response>>;

    struct InGame {
        struct MessageHandler {
            InGame& owner;
            Result operator()(auto);
        };

        std::weak_ptr<Session> session;

        size_t gameId;

        Result handleMessage(std::string_view);
    };

    struct AwaitCreationFile {
        std::weak_ptr<Session> session;

        Result handleMessage(std::string_view);
    };

    struct AwaitCreateOrJoin {
        struct MessageHandler {
            AwaitCreateOrJoin& owner;

            Result operator()(JoinGame);
            Result operator()(CreateGame);
            Result operator()(auto);
        };

        std::weak_ptr<Session> session;

        Result handleMessage(std::string_view);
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

  private:
    State state;

    websocket::stream<beast::tcp_stream> ws;
    beast::flat_buffer buffer;

    // Helper methods
    void sendMessage(const Message& msg);
    void sendError(const std::string& errorMsg);
};

}  // namespace networking::session
