#include "Session.h"

#include <iostream>

#include "ChoiceInput.h"
#include "ChoicePrompt.h"
#include "CreateGame.h"
#include "JoinGame.h"
#include "JoinedGame.h"
#include "Parser/Parse.h"
#include "Parser/Spec.h"
#include "RangeInput.h"
#include "RangePrompt.h"
#include "ScoreMessage.h"
#include "TextInput.h"
#include "TextMessage.h"
#include "TextPrompt.h"

namespace networking {

// Static member initialization
size_t Session::nextId_ = 1;

SessionError::SessionError(const boost::system::error_code& ec, const std::string_view reason)
    : runtime_error(std::format("Session Error. What: {}, Reason: {}.", ec.what(), reason)) {}

SessionError::SessionError(const std::string& reason) : runtime_error(reason) {}

Session::Session(ip::tcp::socket&& socket)
    : ws(std::move(socket)), isInitialMessage_(true), expectingBinaryData_(false), id() {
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

    if (isInitialMessage_) {
        handleInitialMessage(message);
    } else if (expectingBinaryData_) {
        handleBinaryData(message);
    } else {
        handleRegularMessage(message);
    }
}

void Session::handleInitialMessage(const std::string& message) {
    try {
        // Parse incoming message as JSON
        GenericMessage genericMsg = GenericMessage::fromJson(message);

        std::cout << "Session #" << id_ << " received " << messageTypeToString(genericMsg.getType())
                  << " message\n";

        switch (genericMsg.getType()) {
            case MessageType::CREATE_GAME: {
                CreateGame createMsg = genericMsg.toCreateGame();
                handleCreateGame(createMsg);
                break;
            }
            case MessageType::JOIN_GAME: {
                JoinGame joinMsg = genericMsg.toJoinGame();
                handleJoinGame(joinMsg);
                break;
            }
            default:
                std::cerr << "Session #" << id_
                          << ": Invalid initial message type (expected CREATE_GAME or JOIN_GAME)\n";
                sendError("Invalid initial message. Expected CREATE_GAME or JOIN_GAME.");
                ws.close(websocket::close_code::policy_error);
                break;
        }
    } catch (const MessageParseException& e) {
        std::cerr << "Session #" << id_ << " JSON parse error: " << e.what() << "\n";
        sendError("Invalid JSON message: " + std::string(e.what()));
        ws.close(websocket::close_code::policy_error);
    } catch (const std::exception& e) {
        std::cerr << "Session #" << id_ << " error handling initial message: " << e.what() << "\n";
        sendError("Error processing message: " + std::string(e.what()));
        ws.close(websocket::close_code::internal_error);
    }
}

void Session::handleBinaryData(const std::string& data) {
    try {
        std::cout << "Session #" << id << " parsing game file...\n";

        // Parse game file using SocialGaming parser
        parser::GameSpec spec;
        parser::Parse parser(data, spec);
        parser.parse();

        std::cout << "Session #" << id << " successfully parsed game:\n";
        std::cout << "  Constants: " << spec.constants.size() << " entries\n";
        std::cout << "  Variables: " << spec.variables.size() << " entries\n";
        std::cout << "  Per-player: " << spec.perPlayer.size() << " entries\n";
        std::cout << "  Per-audience: " << spec.perAudience.size() << " entries\n";

        expectingBinaryData_ = false;

        // TODO: Actually create the game and get real game ID
        // For now, use session ID as placeholder game ID
        gameId_ = id_;

        // Send JOINED_GAME response with game ID
        JoinedGame response(gameId_.value());
        sendMessage(response);

    } catch (const std::exception& e) {
        std::cerr << "Session #" << id_ << " parse error: " << e.what() << "\n";
        sendError("Failed to parse game file: " + std::string(e.what()));
        ws.close(websocket::close_code::internal_error);
    }
}

void Session::handleRegularMessage(const std::string& message) {
    try {
        // Parse incoming message as JSON
        GenericMessage genericMsg = GenericMessage::fromJson(message);

        std::cout << "Session #" << id_ << " received " << messageTypeToString(genericMsg.getType())
                  << " message\n";

        // Route message to appropriate handler based on type
        switch (genericMsg.getType()) {
            case MessageType::CHOICE_INPUT: {
                ChoiceInput choiceMsg = genericMsg.toChoiceInput();
                handleChoiceInput(choiceMsg);
                break;
            }
            case MessageType::TEXT_INPUT: {
                TextInput textMsg = genericMsg.toTextInput();
                handleTextInput(textMsg);
                break;
            }
            case MessageType::RANGE_INPUT: {
                RangeInput rangeMsg = genericMsg.toRangeInput();
                handleRangeInput(rangeMsg);
                break;
            }
            case MessageType::CREATE_GAME:
            case MessageType::JOIN_GAME:
                std::cerr << "Session #" << id_
                          << ": Cannot create/join game after initial connection\n";
                sendError("Game already joined. Cannot create or join another game.");
                break;
            default:
                std::cerr << "Session #" << id_ << ": Unexpected message type: "
                          << messageTypeToString(genericMsg.getType()) << "\n";
                sendError("Unexpected message type: " + messageTypeToString(genericMsg.getType()));
                break;
        }
    } catch (const MessageParseException& e) {
        std::cerr << "Session #" << id_ << " JSON parse error: " << e.what() << "\n";
        sendError("Invalid JSON message: " + std::string(e.what()));
    } catch (const MessageTypeException& e) {
        std::cerr << "Session #" << id_ << " message type error: " << e.what() << "\n";
        sendError("Message type error: " + std::string(e.what()));
    } catch (const std::exception& e) {
        std::cerr << "Session #" << id_ << " error handling message: " << e.what() << "\n";
        sendError("Error processing message: " + std::string(e.what()));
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

// ========== Message Handler Stubs ==========
// These are stubbed implementations to be completed when game logic is integrated

void Session::handleCreateGame(const CreateGame& msg) {
    std::cout << "Session #" << id_ << " handling CREATE_GAME\n";

    // TODO: Integrate with actual game creation logic
    // For now, just set state to expect binary game file upload

    isInitialMessage_ = false;
    expectingBinaryData_ = true;

    std::cout << "Session #" << id_ << " waiting for game file upload\n";
}

void Session::handleJoinGame(const JoinGame& msg) {
    std::cout << "Session #" << id_ << " handling JOIN_GAME for game ID: " << msg.getGameId()
              << "\n";

    // TODO: Integrate with actual game joining logic
    // - Verify game exists
    // - Add player to game
    // - Send initial game state

    isInitialMessage_ = false;
    gameId_ = msg.getGameId();

    // Send confirmation that join was successful
    JoinedGame response(gameId_.value());
    sendMessage(response);

    std::cout << "Session #" << id_ << " joined game " << gameId_.value() << " (STUB)\n";
}

void Session::handleChoiceInput(const ChoiceInput& msg) {
    std::cout << "Session #" << id_ << " handling CHOICE_INPUT: choice='" << msg.getChoice()
              << "'\n";

    // TODO: Integrate with game logic
    // - Validate choice is valid for current game state
    // - Process player's choice
    // - Update game state
    // - Send response/next prompt if needed

    std::cout << "Session #" << id_ << " choice input processed (STUB)\n";
}

void Session::handleTextInput(const TextInput& msg) {
    std::cout << "Session #" << id_ << " handling TEXT_INPUT: text='" << msg.getText() << "'\n";

    // TODO: Integrate with game logic
    // - Validate text input
    // - Process player's text response
    // - Update game state
    // - Send response/next prompt if needed

    std::cout << "Session #" << id_ << " text input processed (STUB)\n";
}

void Session::handleRangeInput(const RangeInput& msg) {
    std::cout << "Session #" << id_ << " handling RANGE_INPUT: value=" << msg.getValue() << "\n";

    // TODO: Integrate with game logic
    // - Validate value is within expected range
    // - Process player's numeric input
    // - Update game state
    // - Send response/next prompt if needed

    std::cout << "Session #" << id_ << " range input processed (STUB)\n";
}

// ========== Helper Methods ==========

void Session::sendMessage(const Message& msg) {
    std::string json = msg.toJson();

    std::cout << "Session #" << id_ << " sending " << messageTypeToString(msg.getType())
              << " message: " << json << "\n";

    ws.text(true);
    ws.async_write(net::buffer(json),
                   beast::bind_front_handler(&Session::onWrite, shared_from_this()));
}

void Session::sendError(const std::string& errorMsg) {
    std::cerr << "Session #" << id_ << " sending error: " << errorMsg << "\n";

    // Create a simple error message (could be enhanced with a dedicated ErrorMessage class)
    std::string errorJson = "{\"type\":\"ERROR\",\"message\":\"" + errorMsg + "\"}";

    ws.text(true);
    ws.async_write(net::buffer(errorJson),
                   beast::bind_front_handler(&Session::onWrite, shared_from_this()));
}

void Session::handleNetworkingMessages(const nlohmann::json& json) {
    try {
        // Convert JSON to GenericMessage
        GenericMessage genericMsg = GenericMessage::fromJson(json.dump());

        std::cout << "Session #" << id_ << " received " << messageTypeToString(genericMsg.getType())
                  << " message\n";

        // Route message to appropriate handler based on type
        switch (genericMsg.getType()) {
            case MessageType::TEXT_MESSAGE: {
                TextMessage msg = genericMsg.toTextMessage();
                handleTextMessage(msg);
                break;
            }
            case MessageType::SCORE: {
                ScoreMessage msg = genericMsg.toScoreMessage();
                handleScoreMessage(msg);
                break;
            }
            case MessageType::CHOICE_PROMPT: {
                ChoicePrompt msg = genericMsg.toChoicePrompt();
                handleChoicePrompt(msg);
                break;
            }
            case MessageType::TEXT_PROMPT: {
                TextPrompt msg = genericMsg.toTextPrompt();
                handleTextPrompt(msg);
                break;
            }
            case MessageType::RANGE_PROMPT: {
                RangePrompt msg = genericMsg.toRangePrompt();
                handleRangePrompt(msg);
                break;
            }
            case MessageType::CREATE_GAME: {
                CreateGame msg = genericMsg.toCreateGame();
                handleCreateGame(msg);
                break;
            }
            case MessageType::JOIN_GAME: {
                JoinGame msg = genericMsg.toJoinGame();
                handleJoinGame(msg);
                break;
            }
            case MessageType::JOINED_GAME: {
                JoinedGame msg = genericMsg.toJoinedGame();
                handleJoinedGame(msg);
                break;
            }
            case MessageType::CHOICE_INPUT: {
                ChoiceInput msg = genericMsg.toChoiceInput();
                handleChoiceInput(msg);
                break;
            }
            case MessageType::TEXT_INPUT: {
                TextInput msg = genericMsg.toTextInput();
                handleTextInput(msg);
                break;
            }
            case MessageType::RANGE_INPUT: {
                RangeInput msg = genericMsg.toRangeInput();
                handleRangeInput(msg);
                break;
            }
            case MessageType::UNKNOWN:
            default:
                std::cerr << "Session #" << id_ << ": Unexpected message type: "
                          << messageTypeToString(genericMsg.getType()) << "\n";
                sendError("Unexpected message type: " + messageTypeToString(genericMsg.getType()));
                break;
        }
    } catch (const MessageParseException& e) {
        std::cerr << "Session #" << id_ << " JSON parsing error: " << e.what() << "\n";
        sendError("JSON parsing error: " + std::string(e.what()));
    } catch (const MessageTypeException& e) {
        std::cerr << "Session #" << id_ << " message type error: " << e.what() << "\n";
        sendError("Message type error: " + std::string(e.what()));
    } catch (const std::exception& e) {
        std::cerr << "Session #" << id_ << " error processing message: " << e.what() << "\n";
        sendError("Error processing message: " + std::string(e.what()));
    }
}

// Handler stubs - to be implemented by game logic
void Session::handleTextMessage(const TextMessage& msg) {
    // TODO: Implement text message handling
}

void Session::handleScoreMessage(const ScoreMessage& msg) {
    // TODO: Implement score message handling
}

void Session::handleChoicePrompt(const ChoicePrompt& msg) {
    // TODO: Implement choice prompt handling
}

void Session::handleTextPrompt(const TextPrompt& msg) {
    // TODO: Implement text prompt handling
}

void Session::handleRangePrompt(const RangePrompt& msg) {
    // TODO: Implement range prompt handling
}

void Session::handleJoinedGame(const JoinedGame& msg) {
    // TODO: Implement joined game handling
}

// ========== Message Handler Stubs ==========
// These are stubbed implementations to be completed when game logic is integrated

void Session::handleCreateGame(const CreateGame& msg) {
    std::cout << "Session #" << id_ << " handling CREATE_GAME\n";

    // TODO: Integrate with actual game creation logic
    // For now, just set state to expect binary game file upload

    isInitialMessage_ = false;
    expectingBinaryData_ = true;

    std::cout << "Session #" << id_ << " waiting for game file upload\n";
}

void Session::handleJoinGame(const JoinGame& msg) {
    std::cout << "Session #" << id_ << " handling JOIN_GAME for game ID: " << msg.getGameId()
              << "\n";

    // TODO: Integrate with actual game joining logic
    // - Verify game exists
    // - Add player to game
    // - Send initial game state

    isInitialMessage_ = false;
    gameId_ = msg.getGameId();

    // Send confirmation that join was successful
    JoinedGame response(gameId_.value());
    sendMessage(response);

    std::cout << "Session #" << id_ << " joined game " << gameId_.value() << " (STUB)\n";
}

void Session::handleChoiceInput(const ChoiceInput& msg) {
    std::cout << "Session #" << id_ << " handling CHOICE_INPUT: choice='" << msg.getChoice()
              << "'\n";

    // TODO: Integrate with game logic
    // - Validate choice is valid for current game state
    // - Process player's choice
    // - Update game state
    // - Send response/next prompt if needed

    std::cout << "Session #" << id_ << " choice input processed (STUB)\n";
}

void Session::handleTextInput(const TextInput& msg) {
    std::cout << "Session #" << id_ << " handling TEXT_INPUT: text='" << msg.getText() << "'\n";

    // TODO: Integrate with game logic
    // - Validate text input
    // - Process player's text response
    // - Update game state
    // - Send response/next prompt if needed

    std::cout << "Session #" << id_ << " text input processed (STUB)\n";
}

void Session::handleRangeInput(const RangeInput& msg) {
    std::cout << "Session #" << id_ << " handling RANGE_INPUT: value=" << msg.getValue() << "\n";

    // TODO: Integrate with game logic
    // - Validate value is within expected range
    // - Process player's numeric input
    // - Update game state
    // - Send response/next prompt if needed

    std::cout << "Session #" << id_ << " range input processed (STUB)\n";
}

// ========== Helper Methods ==========

void Session::sendMessage(const Message& msg) {
    std::string json = msg.toJson();

    std::cout << "Session #" << id_ << " sending " << messageTypeToString(msg.getType())
              << " message: " << json << "\n";

    ws.text(true);
    ws.async_write(net::buffer(json),
                   beast::bind_front_handler(&Session::onWrite, shared_from_this()));
}

void Session::sendError(const std::string& errorMsg) {
    std::cerr << "Session #" << id_ << " sending error: " << errorMsg << "\n";

    // Create a simple error message (could be enhanced with a dedicated ErrorMessage class)
    std::string errorJson = "{\"type\":\"ERROR\",\"message\":\"" + errorMsg + "\"}";

    ws.text(true);
    ws.async_write(net::buffer(errorJson),
                   beast::bind_front_handler(&Session::onWrite, shared_from_this()));
}

void Session::handleNetworkingMessages(const nlohmann::json& json) {
    try {
        // Convert JSON to GenericMessage
        GenericMessage genericMsg = GenericMessage::fromJson(json.dump());

        std::cout << "Session #" << id_ << " received " << messageTypeToString(genericMsg.getType())
                  << " message\n";

        // Route message to appropriate handler based on type
        switch (genericMsg.getType()) {
            case MessageType::TEXT_MESSAGE: {
                TextMessage msg = genericMsg.toTextMessage();
                handleTextMessage(msg);
                break;
            }
            case MessageType::SCORE: {
                ScoreMessage msg = genericMsg.toScoreMessage();
                handleScoreMessage(msg);
                break;
            }
            case MessageType::CHOICE_PROMPT: {
                ChoicePrompt msg = genericMsg.toChoicePrompt();
                handleChoicePrompt(msg);
                break;
            }
            case MessageType::TEXT_PROMPT: {
                TextPrompt msg = genericMsg.toTextPrompt();
                handleTextPrompt(msg);
                break;
            }
            case MessageType::RANGE_PROMPT: {
                RangePrompt msg = genericMsg.toRangePrompt();
                handleRangePrompt(msg);
                break;
            }
            case MessageType::CREATE_GAME: {
                CreateGame msg = genericMsg.toCreateGame();
                handleCreateGame(msg);
                break;
            }
            case MessageType::JOIN_GAME: {
                JoinGame msg = genericMsg.toJoinGame();
                handleJoinGame(msg);
                break;
            }
            case MessageType::JOINED_GAME: {
                JoinedGame msg = genericMsg.toJoinedGame();
                handleJoinedGame(msg);
                break;
            }
            case MessageType::CHOICE_INPUT: {
                ChoiceInput msg = genericMsg.toChoiceInput();
                handleChoiceInput(msg);
                break;
            }
            case MessageType::TEXT_INPUT: {
                TextInput msg = genericMsg.toTextInput();
                handleTextInput(msg);
                break;
            }
            case MessageType::RANGE_INPUT: {
                RangeInput msg = genericMsg.toRangeInput();
                handleRangeInput(msg);
                break;
            }
            case MessageType::UNKNOWN:
            default:
                std::cerr << "Session #" << id_ << ": Unexpected message type: "
                          << messageTypeToString(genericMsg.getType()) << "\n";
                sendError("Unexpected message type: " + messageTypeToString(genericMsg.getType()));
                break;
        }
    } catch (const MessageParseException& e) {
        std::cerr << "Session #" << id_ << " JSON parsing error: " << e.what() << "\n";
        sendError("JSON parsing error: " + std::string(e.what()));
    } catch (const MessageTypeException& e) {
        std::cerr << "Session #" << id_ << " message type error: " << e.what() << "\n";
        sendError("Message type error: " + std::string(e.what()));
    } catch (const std::exception& e) {
        std::cerr << "Session #" << id_ << " error processing message: " << e.what() << "\n";
        sendError("Error processing message: " + std::string(e.what()));
    }
}

// Handler stubs - to be implemented by game logic
void Session::handleTextMessage(const TextMessage& msg) {
    // TODO: Implement text message handling
}

void Session::handleScoreMessage(const ScoreMessage& msg) {
    // TODO: Implement score message handling
}

void Session::handleChoicePrompt(const ChoicePrompt& msg) {
    // TODO: Implement choice prompt handling
}

void Session::handleTextPrompt(const TextPrompt& msg) {
    // TODO: Implement text prompt handling
}

void Session::handleRangePrompt(const RangePrompt& msg) {
    // TODO: Implement range prompt handling
}

void Session::handleJoinedGame(const JoinedGame& msg) {
    // TODO: Implement joined game handling
}

}  // namespace networking
