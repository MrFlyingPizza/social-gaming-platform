#include "Session.h"

#include <iostream>

#include "Parser/Parse.h"

namespace networking::session {

SessionError::SessionError(const boost::system::error_code& ec, const std::string_view reason)
    : runtime_error(std::format("Session Error. What: {}, Reason: {}.", ec.what(), reason)) {}

SessionError::SessionError(const std::string& reason) : runtime_error(reason) {}

Session::Session(ip::tcp::socket&& socket)
    : id(), state(AwaitCreateOrJoin{shared_from_this()}), ws(std::move(socket)) {
    std::cout << "WebSocket session #" << id << " created\n";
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
            std::cerr << "Session #" << self->id << " WebSocket accept error: " << ec.message()
                      << "\n";
            return;
        }
        std::cout << "Session #" << self->id << " WebSocket connected\n";
        self->doRead();
    });
}

void Session::onAccept(beast::error_code ec) {
    if (ec) {
        std::cerr << "Session #" << id << " accept error: " << ec.message() << "\n";
        return;
    }
    std::cout << "Session #" << id << " accepted\n";
    doRead();
}

void Session::doRead() {
    ws.async_read(buffer, beast::bind_front_handler(&Session::onRead, shared_from_this()));
}

void Session::onRead(beast::error_code ec, std::size_t byte_count) {
    boost::ignore_unused(byte_count);

    if (ec == websocket::error::closed) {
        std::cout << "Session #" << id << " closed\n";
        return;
    }
    if (ec) {
        std::cerr << "Session #" << id << " read error: " << ec.message() << "\n";
        return;
    }

    std::string message = beast::buffers_to_string(buffer.data());
    buffer.consume(buffer.size());

    std::cout << "Session #" << id << " received message (" << message.length()
              << " bytes): " << (message.length() > 100 ? message.substr(0, 100) + "..." : message)
              << "\n";

    try {
        auto [maybeNewState, maybeResponse] =
            std::visit([&](auto& state) { return state.handleMessage(message); }, state);
        if (auto newState = maybeNewState) {
            state = *newState;
        }
        if (auto response = maybeResponse) {
            std::visit([this](auto response) { sendMessage(response); }, *response);
        }
    } catch (const MessageParseException& e) {
        std::cerr << "Session #" << id << " JSON parse error: " << e.what() << "\n";
        sendError("Invalid JSON message: " + std::string(e.what()));
        ws.close(websocket::close_code::policy_error);
    } catch (const std::exception& e) {
        std::cerr << "Session #" << id << " error handling initial message: " << e.what() << "\n";
        sendError("Error processing message: " + std::string(e.what()));
        ws.close(websocket::close_code::internal_error);
    }
}

void Session::onWrite(beast::error_code ec, std::size_t byte_count) {
    boost::ignore_unused(byte_count);

    if (ec) {
        std::cerr << "Session #" << id << " write error: " << ec.message() << "\n";
        return;
    }

    // Continue reading
    doRead();
}

// ========== Helper Methods ==========

void Session::sendMessage(const Message& msg) {
    std::string json = msg.toJson();

    std::cout << "Session #" << id << " sending " << messageTypeToString(msg.getType())
              << " message: " << json << "\n";

    ws.text(true);
    ws.async_write(net::buffer(json),
                   beast::bind_front_handler(&Session::onWrite, shared_from_this()));
}

void Session::sendError(const std::string& errorMsg) {
    std::cerr << "Session #" << id << " sending error: " << errorMsg << "\n";

    // Create a simple error message (could be enhanced with a dedicated ErrorMessage class)
    std::string errorJson = "{\"type\":\"ERROR\",\"message\":\"" + errorMsg + "\"}";

    ws.text(true);
    ws.async_write(net::buffer(errorJson),
                   beast::bind_front_handler(&Session::onWrite, shared_from_this()));
}

// ========== Message Handlers ==========

Session::Result Session::InGame::MessageHandler::operator()(auto message) {
    auto sessionPtr = owner.session.lock();
    std::cout << "Session #" << sessionPtr->id << " ignored message.\n";
    return {std::nullopt, std::nullopt};
};

Session::Result Session::InGame::handleMessage(std::string_view message) {
    auto sessionPtr = session.lock();
    std::cout << "Session #" << sessionPtr->id
              << " is In-Game, handling is unimplemented for message: " << message << "\n";
    return std::visit(MessageHandler{*this}, MessageParser::parseJson(message));
}

Session::Result Session::AwaitCreationFile::handleMessage(std::string_view data) {
    auto sessionPtr = session.lock();
    std::cout << "Session #" << sessionPtr->id << " parsing game file...\n";

    // Parse game file using SocialGaming parser
    parser::GameSpec spec;
    parser::Parse parser(std::string(data), spec);
    parser.parse();

    std::cout << "Session #" << sessionPtr->id << " successfully parsed game:\n";
    std::cout << "  Constants: " << spec.constants.size() << " entries\n";
    std::cout << "  Variables: " << spec.variables.size() << " entries\n";
    std::cout << "  Per-player: " << spec.perPlayer.size() << " entries\n";
    std::cout << "  Per-audience: " << spec.perAudience.size() << " entries\n";

    return {InGame{session, sessionPtr->id.value}, JoinedGame{sessionPtr->id.value}};
}

Session::Result Session::AwaitCreateOrJoin::MessageHandler::operator()(JoinGame message) {
    auto sessionPtr = owner.session.lock();
    auto gameId = message.getGameId();
    std::cout << "Session #" << sessionPtr->id << " handling JOIN_GAME for game ID: " << gameId
              << "\n";
    return {InGame{owner.session, gameId}, JoinedGame{gameId}};
}

Session::Result Session::AwaitCreateOrJoin::MessageHandler::operator()(CreateGame message) {
    auto sessionPtr = owner.session.lock();
    std::cout << "Session #" << sessionPtr->id << " handling CREATE_GAME, awaiting creation file\n";
    return {AwaitCreationFile{owner.session}, std::nullopt};
}

Session::Result Session::AwaitCreateOrJoin::MessageHandler::operator()(auto message) {
    throw SessionError("Unexpected message.");
};

Session::Result Session::AwaitCreateOrJoin::handleMessage(std::string_view message) {
    return std::visit(MessageHandler{*this}, MessageParser::parseJson(message));
}

}  // namespace networking::session