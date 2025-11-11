#include "HttpSession.h"

#include <iostream>

#include "Session.h"

namespace networking {

using namespace networking::session;

HttpSession::HttpSession(ip::tcp::socket socket, const std::string& htmlContent)
    : socket_(std::move(socket)), htmlContent_(htmlContent) {}

void HttpSession::run() {
    doRead();
}

void HttpSession::doRead() {
    req_ = {};
    http::async_read(socket_, buffer_, req_,
                     [self = shared_from_this()](beast::error_code ec, std::size_t bytes) {
                         if (ec) {
                             if (ec != http::error::end_of_stream) {
                                 std::cerr << "HTTP read error: " << ec.message() << "\n";
                             }
                             return;
                         }
                         self->handleRequest();
                     });
}

void HttpSession::handleRequest() {
    // Check if this is a WebSocket upgrade request
    if (websocket::is_upgrade(req_)) {
        std::cout << "WebSocket upgrade requested\n";
        // Create a WebSocket session and transfer the socket
        std::make_shared<Session>(std::move(socket_))->run(std::move(req_));
        return;
    }

    // Otherwise, serve the HTML file
    std::cout << "Serving HTML file\n";
    http::response<http::string_body> res{http::status::ok, req_.version()};
    res.set(http::field::server, "Social Gaming Server");
    res.set(http::field::content_type, "text/html");
    res.keep_alive(req_.keep_alive());
    res.body() = htmlContent_;
    res.prepare_payload();

    // Send the response
    http::async_write(socket_, res,
                      [self = shared_from_this()](beast::error_code ec, std::size_t bytes) {
                          if (ec) {
                              std::cerr << "HTTP write error: " << ec.message() << "\n";
                          }
                          self->socket_.shutdown(ip::tcp::socket::shutdown_send, ec);
                      });
}

}  // namespace networking
