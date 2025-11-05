#ifndef NETWORKING_SESSION_H
#define NETWORKING_SESSION_H

#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <memory>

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

  private:
    void handleInitialMessage(const std::string& message);
    void handleBinaryData(const std::string& data);
    void handleRegularMessage(const std::string& message);
};
}  // namespace networking

#endif  // NETWORKING_SESSION_H
