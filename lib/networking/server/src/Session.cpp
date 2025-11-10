#include "Session.h"

#include <iostream>

namespace networking {
SessionError::SessionError(const boost::system::error_code& ec, const std::string_view reason)
    : runtime_error(std::format("Session Error. What: {}, Reason: {}.", ec.what(), reason)) {}

SessionError::SessionError(const std::string& reason) : runtime_error(reason) {}

size_t SessionId::id_counter = 1;
SessionId::SessionId() : value(id_counter++) {}
bool SessionId::operator==(const SessionId& rhs) const {
    return value == rhs.value;
}

Session::Session(ip::tcp::socket&& socket) : ws(std::move(socket)) {}
void Session::start() {
    ws.set_option(websocket::stream_base::timeout::suggested(beast::role_type::server));
    ws.set_option(websocket::stream_base::decorator([](websocket::response_type& res) {
        res.set(http::field::server, std::string("social-gaming-server"));
    }));
    ws.async_accept(beast::bind_front_handler(&Session::onAccept, shared_from_this()));
}

void Session::onWrite(beast::error_code ec, std::size_t byte_count) {
    boost::ignore_unused(byte_count);

    if (ec) {
        throw SessionError(ec, "session on write");
    }
    buffer.consume(buffer.size());
    doRead();
}

void Session::onRead(beast::error_code ec, std::size_t byte_count) {
    boost::ignore_unused(byte_count);
    if (ec == websocket::error::closed) {
        std::cout << "Socket closed" << std::endl;
        return;
    }
    if (ec) {
        throw SessionError(ec, "session on read");
    }
    ws.text(ws.got_text());
    ws.async_write(buffer.data(), beast::bind_front_handler(&Session::onWrite, shared_from_this()));
}

void Session::doRead() {
    ws.async_read(buffer, beast::bind_front_handler(&Session::onRead, shared_from_this()));
}

void Session::onAccept(beast::error_code ec) {
    if (ec) {
        throw SessionError(ec, "session accept");
    }
    doRead();
}
}  // namespace networking
