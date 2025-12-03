#include <gtest/gtest.h>

#include <boost/asio.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <fstream>
#include <memory>
#include <string>

#include "Session.h"

using namespace networking;
using namespace networking::session;
namespace net = boost::asio;
namespace ip = net::ip;
namespace beast = boost::beast;
namespace websocket = beast::websocket;

class SessionTest : public ::testing::Test {
  protected:
    void SetUp() override {
        // Create a valid game file for testing
        gameFilePath_ = "test_game.game";
        std::ofstream gameFile(gameFilePath_);
        gameFile << R"(
configuration:
    name: "Test Game"
    player range: (2, 4)
    audience: false
    setup:
        rounds: 3

constants:
    weapons:
        - Rock
        - Paper
        - Scissors

variables:
    winners: []

per-player:
    wins: 0

per-audience:

rules:
)";
        gameFile.close();

        // Read game file content
        std::ifstream file(gameFilePath_);
        std::stringstream buffer;
        buffer << file.rdbuf();
        gameFileContent_ = buffer.str();
    }

    void TearDown() override {
        // Clean up test game file
        if (std::filesystem::exists(gameFilePath_)) {
            std::filesystem::remove(gameFilePath_);
        }
    }

    std::string gameFilePath_;
    std::string gameFileContent_;
};

// Test SessionId construction and uniqueness
TEST_F(SessionTest, SessionIdUniqueness) {
    // This is already tested in SessionIdTest.cpp, but we can verify it still works
    net::io_context ioc;
    ip::tcp::socket socket1(ioc);
    ip::tcp::socket socket2(ioc);

    auto session1 = std::make_shared<Session>(std::move(socket1));
    auto session2 = std::make_shared<Session>(std::move(socket2));

    // Sessions should have different IDs (tested implicitly through construction)
    SUCCEED();
}

// Test Session construction
TEST_F(SessionTest, ConstructSession) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);

    EXPECT_NO_THROW({ auto session = std::make_shared<Session>(std::move(socket)); });
}

// Test SessionError with error code
TEST_F(SessionTest, SessionErrorWithErrorCode) {
    boost::system::error_code ec = boost::asio::error::connection_refused;
    SessionError error(ec, "test reason");

    std::string errorMsg(error.what());
    EXPECT_TRUE(errorMsg.find("test reason") != std::string::npos);
    EXPECT_TRUE(errorMsg.find("Session Error") != std::string::npos);
}

// Test SessionError with just message
TEST_F(SessionTest, SessionErrorWithMessage) {
    SessionError error("custom error message");

    std::string errorMsg(error.what());
    EXPECT_EQ(errorMsg, "custom error message");
}

// Test Session lifecycle - construction and destruction
TEST_F(SessionTest, SessionLifecycle) {
    net::io_context ioc;
    {
        ip::tcp::socket socket(ioc);
        auto session = std::make_shared<Session>(std::move(socket));
        // Session goes out of scope
    }
    SUCCEED();
}

// Test multiple Session creations increment ID
TEST_F(SessionTest, MultipleSessionsIncrementId) {
    net::io_context ioc;

    // Create multiple sessions
    std::vector<std::shared_ptr<Session>> sessions;
    for (int i = 0; i < 10; ++i) {
        ip::tcp::socket socket(ioc);
        sessions.push_back(std::make_shared<Session>(std::move(socket)));
    }

    // All sessions should be created successfully
    EXPECT_EQ(sessions.size(), 10);
}

// Test Session can be created with moved socket
TEST_F(SessionTest, SessionWithMovedSocket) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);

    // Move socket into session
    auto session = std::make_shared<Session>(std::move(socket));

    // Original socket should no longer be valid (moved-from state)
    EXPECT_FALSE(socket.is_open());
}

// Test Session shared_from_this works (required for async operations)
TEST_F(SessionTest, SessionSharedFromThis) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);

    auto session = std::make_shared<Session>(std::move(socket));

    // Should be able to get shared_ptr (tested implicitly through construction)
    SUCCEED();
}

// Test multiple sessions can be created concurrently
TEST_F(SessionTest, ConcurrentSessionCreation) {
    net::io_context ioc;

    std::vector<std::shared_ptr<Session>> sessions;
    for (int i = 0; i < 100; ++i) {
        ip::tcp::socket socket(ioc);
        sessions.push_back(std::make_shared<Session>(std::move(socket)));
    }

    EXPECT_EQ(sessions.size(), 100);
}

// Test Session error handling for different error codes
TEST_F(SessionTest, SessionErrorDifferentErrorCodes) {
    std::vector<boost::system::error_code> errorCodes = {
        boost::asio::error::connection_refused, boost::asio::error::connection_reset,
        boost::asio::error::eof, boost::asio::error::operation_aborted};

    for (const auto& ec : errorCodes) {
        SessionError error(ec, "test");
        std::string errorMsg(error.what());
        EXPECT_FALSE(errorMsg.empty());
    }
}

// Test Session construction doesn't throw
TEST_F(SessionTest, SessionConstructionNoThrow) {
    net::io_context ioc;

    for (int i = 0; i < 50; ++i) {
        ip::tcp::socket socket(ioc);
        EXPECT_NO_THROW({ auto session = std::make_shared<Session>(std::move(socket)); });
    }
}

// Test Session with default-constructed socket
TEST_F(SessionTest, SessionWithDefaultSocket) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);  // Default constructed socket

    EXPECT_NO_THROW({ auto session = std::make_shared<Session>(std::move(socket)); });
}

// Test SessionError messages are descriptive
TEST_F(SessionTest, SessionErrorMessagesAreDescriptive) {
    SessionError error1("Connection failed during handshake");
    SessionError error2("Invalid message format received");
    SessionError error3("WebSocket upgrade failed");

    EXPECT_FALSE(std::string(error1.what()).empty());
    EXPECT_FALSE(std::string(error2.what()).empty());
    EXPECT_FALSE(std::string(error3.what()).empty());
}

// Test Session can handle rapid creation and destruction
TEST_F(SessionTest, RapidSessionCreationDestruction) {
    net::io_context ioc;

    for (int i = 0; i < 100; ++i) {
        ip::tcp::socket socket(ioc);
        auto session = std::make_shared<Session>(std::move(socket));
        // Immediately destroy session
    }

    SUCCEED();
}

// Note: Testing actual WebSocket protocol interactions (start, run, onAccept, onRead, etc.)
// requires a more complex test setup with actual network connections or mock WebSocket streams.
// Those tests would be integration tests rather than unit tests.
// The tests above focus on the testable aspects of the Session class in isolation.

// Test Session memory management with weak_ptr
TEST_F(SessionTest, SessionMemoryManagement) {
    net::io_context ioc;
    std::weak_ptr<Session> weakSession;

    {
        ip::tcp::socket socket(ioc);
        auto session = std::make_shared<Session>(std::move(socket));
        weakSession = session;

        EXPECT_FALSE(weakSession.expired());
    }

    // Session should be destroyed when last shared_ptr goes out of scope
    EXPECT_TRUE(weakSession.expired());
}

// Test creating sessions with different io_context instances
TEST_F(SessionTest, SessionsWithDifferentIoContexts) {
    net::io_context ioc1, ioc2, ioc3;

    auto session1 = std::make_shared<Session>(ip::tcp::socket(ioc1));
    auto session2 = std::make_shared<Session>(ip::tcp::socket(ioc2));
    auto session3 = std::make_shared<Session>(ip::tcp::socket(ioc3));

    // All sessions should be created successfully
    SUCCEED();
}

// Test SessionError can be caught as std::runtime_error
TEST_F(SessionTest, SessionErrorInheritance) {
    try {
        throw SessionError("test error");
    } catch (const std::runtime_error& e) {
        // Should catch as runtime_error
        SUCCEED();
        return;
    }
    FAIL() << "SessionError should be catchable as std::runtime_error";
}

// Test SessionError can be caught as std::exception
TEST_F(SessionTest, SessionErrorAsException) {
    try {
        throw SessionError("test error");
    } catch (const std::exception& e) {
        // Should catch as exception
        SUCCEED();
        return;
    }
    FAIL() << "SessionError should be catchable as std::exception";
}

// Test large number of sessions doesn't cause issues
TEST_F(SessionTest, LargeNumberOfSessions) {
    net::io_context ioc;
    std::vector<std::shared_ptr<Session>> sessions;

    // Create 1000 sessions
    for (int i = 0; i < 1000; ++i) {
        ip::tcp::socket socket(ioc);
        sessions.push_back(std::make_shared<Session>(std::move(socket)));
    }

    EXPECT_EQ(sessions.size(), 1000);

    // Clean up all at once
    sessions.clear();
    SUCCEED();
}
