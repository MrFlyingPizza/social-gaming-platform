#pragma once

#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <memory>
#include <nlohmann/json.hpp>
#include <optional>

#include "GenericMessage.h"
#include "Message.h"

namespace beast = boost::beast;
namespace net = boost::asio;
namespace ip = net::ip;
namespace http = beast::http;
namespace websocket = beast::websocket;

namespace networking {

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
    websocket::stream<beast::tcp_stream> ws;
    beast::flat_buffer buffer;

    // Protocol state tracking
    size_t id_;
    bool isInitialMessage_;
    bool expectingBinaryData_;
    std::optional<size_t> gameId_;  // Game ID once joined/created

    static size_t nextId_;

  public:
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

    /**
     * Get the session ID
     */
    size_t getId() const {
        return id_;
    }

    /**
     * Get the game ID if session has joined a game
     */
    std::optional<size_t> getGameId() const {
        return gameId_;
    }

  private:
    // Message handling methods
    void handleInitialMessage(const std::string& message);
    void handleBinaryData(const std::string& data);
    void handleRegularMessage(const std::string& message);
    void handleNetworkingMessages(const nlohmann::json& json);

    // JSON message handlers (stubbed - to be implemented by game logic)
    void handleTextMessage(const TextMessage& msg);
    void handleScoreMessage(const ScoreMessage& msg);
    void handleChoicePrompt(const ChoicePrompt& msg);
    void handleTextPrompt(const TextPrompt& msg);
    void handleRangePrompt(const RangePrompt& msg);
    void handleCreateGame(const CreateGame& msg);
    void handleJoinGame(const JoinGame& msg);
    void handleJoinedGame(const JoinedGame& msg);
    void handleChoiceInput(const ChoiceInput& msg);
    void handleTextInput(const TextInput& msg);
    void handleRangeInput(const RangeInput& msg);

    // Helper methods
    void sendMessage(const Message& msg);
    void sendError(const std::string& errorMsg);
};
}  // namespace networking
