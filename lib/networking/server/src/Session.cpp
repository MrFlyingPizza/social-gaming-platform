#include "Session.h"

#include <iostream>

#include "Parse.h"
#include "Spec.h"

namespace networking {

SessionError::SessionError(const boost::system::error_code& ec, const std::string_view reason)
    : runtime_error(std::format("Session Error. What: {}, Reason: {}.", ec.what(), reason)) {}

SessionError::SessionError(const std::string& reason) : runtime_error(reason) {}

size_t SessionId::id_counter = 1;
SessionId::SessionId() : value(id_counter++) {}
bool SessionId::operator==(const SessionId& rhs) const {
    return value == rhs.value;
}

Session::Session(ip::tcp::socket&& socket)
    : ws(std::move(socket)), id_(nextId_++), isInitialMessage_(true), expectingBinaryData_(false) {
    std::cout << "WebSocket session #" << id_ << " created\n";
}

void Session::start() {
    ws.set_option(websocket::stream_base::timeout::suggested(beast::role_type::server));
    ws.set_option(websocket::stream_base::decorator([](websocket::response_type& res) {
        res.set(http::field::server, std::string("Social Gaming Server"));
    }));
    ws.async_accept(beast::bind_front_handler(&Session::onAccept, shared_from_this()));
}

void Session::run(http::request<http::string_body> req) {
    ws.set_option(websocket::stream_base::timeout::suggested(beast::role_type::server));
    ws.set_option(websocket::stream_base::decorator([](websocket::response_type& res) {
        res.set(http::field::server, std::string("Social Gaming Server"));
    }));

    ws.async_accept(req, [self = shared_from_this()](beast::error_code ec) {
        if (ec) {
            std::cerr << "Session #" << self->id_ << " WebSocket accept error: " << ec.message()
                      << "\n";
            return;
        }
        std::cout << "Session #" << self->id_ << " WebSocket connected\n";
        self->doRead();
    });
}

void Session::onAccept(beast::error_code ec) {
    if (ec) {
        std::cerr << "Session #" << id_ << " accept error: " << ec.message() << "\n";
        return;
    }
    std::cout << "Session #" << id_ << " accepted\n";
    doRead();
}

void Session::doRead() {
    ws.async_read(buffer, beast::bind_front_handler(&Session::onRead, shared_from_this()));
}

void Session::onRead(beast::error_code ec, std::size_t byte_count) {
    boost::ignore_unused(byte_count);

    if (ec == websocket::error::closed) {
        std::cout << "Session #" << id_ << " closed\n";
        return;
    }
    if (ec) {
        std::cerr << "Session #" << id_ << " read error: " << ec.message() << "\n";
        return;
    }

    std::string message = beast::buffers_to_string(buffer.data());
    buffer.consume(buffer.size());

    std::cout << "Session #" << id_ << " received message (" << message.length()
              << " bytes): " << (message.length() > 100 ? message.substr(0, 100) + "..." : message)
              << "\n";

    if (isInitialMessage_) {
        handleInitialMessage(message);
    } else if (expectingBinaryData_) {
        handleBinaryData(message);
    } else {
        handleRegularMessage(message);
    }
}

void Session::handleInitialMessage(const std::string& message) {
    if (message.substr(0, 4) == "JOIN") {
        // JOIN command with game ID
        std::string gameId = message.length() > 5 ? message.substr(5) : "";
        if (gameId.length() < 4) {
            std::cerr << "Session #" << id_ << ": Invalid game ID (too short)\n";
            ws.close(websocket::close_code::policy_error);
            return;
        }
        std::cout << "Session #" << id_ << " joined game: " << gameId << "\n";
        isInitialMessage_ = false;

        // Echo JOIN message
        ws.text(true);
        ws.async_write(net::buffer(message),
                       beast::bind_front_handler(&Session::onWrite, shared_from_this()));

    } else if (message == "CREATE") {
        // CREATE command - expect binary data next
        std::cout << "Session #" << id_ << " creating new game, waiting for game file\n";
        isInitialMessage_ = false;
        expectingBinaryData_ = true;

        ws.text(true);
        ws.async_write(net::buffer(std::string("Waiting for game file")),
                       beast::bind_front_handler(&Session::onWrite, shared_from_this()));

    } else {
        std::cerr << "Session #" << id_ << ": Invalid initial message (expected JOIN or CREATE)\n";
        ws.close(websocket::close_code::policy_error);
    }
}

void Session::handleBinaryData(const std::string& data) {
    try {
        std::cout << "Session #" << id_ << " parsing game file...\n";

        // Parse game file using SocialGaming parser
        sg::GameSpec spec;
        sg::Parser parser(data, spec);
        parser.parse();

        std::cout << "Session #" << id_ << " successfully parsed game:\n";
        std::cout << "  Constants: " << spec.constants.size() << " entries\n";
        std::cout << "  Variables: " << spec.variables.size() << " entries\n";
        std::cout << "  Per-player: " << spec.perPlayer.size() << " entries\n";
        std::cout << "  Per-audience: " << spec.perAudience.size() << " entries\n";

        expectingBinaryData_ = false;

        // Send CREATE response
        ws.text(true);
        ws.async_write(net::buffer(std::string("CREATE")),
                       beast::bind_front_handler(&Session::onWrite, shared_from_this()));

    } catch (const std::exception& e) {
        std::cerr << "Session #" << id_ << " parse error: " << e.what() << "\n";
        ws.close(websocket::close_code::internal_error);
    }
}

void Session::handleRegularMessage(const std::string& message) {
    std::cout << "Session #" << id_ << " echoing message\n";

    // Echo back the message
    ws.text(ws.got_text());
    ws.async_write(net::buffer(message),
                   beast::bind_front_handler(&Session::onWrite, shared_from_this()));
}

void Session::onWrite(beast::error_code ec, std::size_t byte_count) {
    boost::ignore_unused(byte_count);

    if (ec) {
        std::cerr << "Session #" << id_ << " write error: " << ec.message() << "\n";
        return;
    }

    // Continue reading
    doRead();
}

}  // namespace networking
