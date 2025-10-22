#include <gtest/gtest.h>

#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <chrono>
#include <fstream>
#include <thread>

namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = net::ip::tcp;

// Helper class to manage a test WebSocket client
class TestWebSocketClient {
  public:
    TestWebSocketClient() : ioc_(1), socket_(ioc_) {}

    bool connect(const std::string& host, const std::string& port) {
        try {
            tcp::resolver resolver{ioc_};
            auto results = resolver.resolve(host, port);

            net::connect(socket_.next_layer(), results);
            socket_.handshake(host, "/");
            return true;
        } catch (const std::exception& e) {
            error_ = e.what();
            return false;
        }
    }

    bool send(const std::string& message) {
        try {
            socket_.write(net::buffer(message));
            return true;
        } catch (const std::exception& e) {
            error_ = e.what();
            return false;
        }
    }

    std::string receive() {
        try {
            beast::flat_buffer buffer;
            socket_.read(buffer);
            return beast::buffers_to_string(buffer.data());
        } catch (const std::exception& e) {
            error_ = e.what();
            return "";
        }
    }

    void close() {
        try {
            socket_.close(websocket::close_code::normal);
        } catch (const std::exception&) {
            // Ignore close errors
        }
    }

    std::string getError() const {
        return error_;
    }

  private:
    net::io_context ioc_;
    websocket::stream<tcp::socket> socket_;
    std::string error_;
};

// Helper class to manage a test HTTP client
class TestHttpClient {
  public:
    TestHttpClient() : ioc_(1), socket_(ioc_) {}

    bool connect(const std::string& host, const std::string& port) {
        try {
            tcp::resolver resolver{ioc_};
            auto results = resolver.resolve(host, port);
            net::connect(socket_, results);
            return true;
        } catch (const std::exception& e) {
            error_ = e.what();
            return false;
        }
    }

    std::string getPage(const std::string& target = "/") {
        try {
            http::request<http::string_body> req{http::verb::get, target, 11};
            req.set(http::field::host, "localhost");
            req.set(http::field::user_agent, "EchoServerTest");

            http::write(socket_, req);

            beast::flat_buffer buffer;
            http::response<http::string_body> res;
            http::read(socket_, buffer, res);

            return res.body();
        } catch (const std::exception& e) {
            error_ = e.what();
            return "";
        }
    }

    std::string getError() const {
        return error_;
    }

  private:
    net::io_context ioc_;
    tcp::socket socket_;
    std::string error_;
};

// Test fixture for Echo Server tests
class EchoServerTest : public ::testing::Test {
  protected:
    void SetUp() override {
        // Create a temporary HTML file for testing
        htmlFile_ = "/tmp/test_echo_server.html";
        std::ofstream file(htmlFile_);
        file << "<html><body><h1>Test Echo Server</h1></body></html>";
        file.close();
    }

    void TearDown() override {
        // Clean up temporary file
        std::remove(htmlFile_.c_str());
    }

    std::string htmlFile_;
};

// Test WebSocket connection and echo functionality
TEST_F(EchoServerTest, WebSocketEcho) {
    // Note: This test assumes the echo server is running on localhost:8080
    // In a real CI/CD environment, you would start the server programmatically

    TestWebSocketClient client;

    // Attempt to connect - this will fail if server is not running
    // which is expected in unit test environments
    bool connected = client.connect("localhost", "8080");

    if (!connected) {
        // Skip test if server is not available
        GTEST_SKIP() << "Echo server not running on localhost:8080. "
                     << "This test requires a running server. Error: " << client.getError();
    }

    // Test single message echo
    std::string testMessage = "Hello, Echo Server!";
    ASSERT_TRUE(client.send(testMessage));

    std::string response = client.receive();
    EXPECT_EQ(response, testMessage);

    // Test multiple messages
    for (int i = 0; i < 5; ++i) {
        std::string msg = "Message " + std::to_string(i);
        ASSERT_TRUE(client.send(msg));
        std::string resp = client.receive();
        EXPECT_EQ(resp, msg);
    }

    client.close();
}

// Test empty message handling
TEST_F(EchoServerTest, EmptyMessageEcho) {
    TestWebSocketClient client;

    if (!client.connect("localhost", "8080")) {
        GTEST_SKIP() << "Echo server not running on localhost:8080";
    }

    // Send empty string
    std::string emptyMsg = "";
    ASSERT_TRUE(client.send(emptyMsg));

    std::string response = client.receive();
    EXPECT_EQ(response, emptyMsg);

    client.close();
}

// Test long message echo
TEST_F(EchoServerTest, LongMessageEcho) {
    TestWebSocketClient client;

    if (!client.connect("localhost", "8080")) {
        GTEST_SKIP() << "Echo server not running on localhost:8080";
    }

    // Create a long message (10KB)
    std::string longMsg(10000, 'A');
    ASSERT_TRUE(client.send(longMsg));

    std::string response = client.receive();
    EXPECT_EQ(response, longMsg);
    EXPECT_EQ(response.length(), 10000);

    client.close();
}

// Test special characters in message
TEST_F(EchoServerTest, SpecialCharactersEcho) {
    TestWebSocketClient client;

    if (!client.connect("localhost", "8080")) {
        GTEST_SKIP() << "Echo server not running on localhost:8080";
    }

    std::string specialMsg = "Test!@#$%^&*()_+-=[]{}|;':\",./<>?`~\n\t\r";
    ASSERT_TRUE(client.send(specialMsg));

    std::string response = client.receive();
    EXPECT_EQ(response, specialMsg);

    client.close();
}

// Test HTTP server serves HTML content
TEST_F(EchoServerTest, HttpServerServesHtml) {
    TestHttpClient client;

    if (!client.connect("localhost", "8080")) {
        GTEST_SKIP() << "Echo server not running on localhost:8080";
    }

    std::string htmlContent = client.getPage("/");

    // Check that we received some HTML content
    EXPECT_FALSE(htmlContent.empty());

    // The content should contain HTML tags
    // (Exact content depends on what the server is serving)
    EXPECT_TRUE(htmlContent.find("<") != std::string::npos);
}

// Test multiple concurrent connections
TEST_F(EchoServerTest, MultipleConcurrentConnections) {
    const int NUM_CLIENTS = 5;
    std::vector<std::unique_ptr<TestWebSocketClient>> clients;

    // Create and connect multiple clients
    for (int i = 0; i < NUM_CLIENTS; ++i) {
        auto client = std::make_unique<TestWebSocketClient>();
        if (!client->connect("localhost", "8080")) {
            GTEST_SKIP() << "Echo server not running on localhost:8080";
        }
        clients.push_back(std::move(client));
    }

    // Each client sends a unique message
    for (int i = 0; i < NUM_CLIENTS; ++i) {
        std::string msg = "Client " + std::to_string(i) + " message";
        ASSERT_TRUE(clients[i]->send(msg));
    }

    // Each client receives their echo
    for (int i = 0; i < NUM_CLIENTS; ++i) {
        std::string expectedMsg = "Client " + std::to_string(i) + " message";
        std::string response = clients[i]->receive();
        EXPECT_EQ(response, expectedMsg);
    }

    // Close all connections
    for (auto& client : clients) {
        client->close();
    }
}

// Test rapid message sending
TEST_F(EchoServerTest, RapidMessageSending) {
    TestWebSocketClient client;

    if (!client.connect("localhost", "8080")) {
        GTEST_SKIP() << "Echo server not running on localhost:8080";
    }

    const int NUM_MESSAGES = 100;

    for (int i = 0; i < NUM_MESSAGES; ++i) {
        std::string msg = "Rapid message " + std::to_string(i);
        ASSERT_TRUE(client.send(msg));

        std::string response = client.receive();
        EXPECT_EQ(response, msg);
    }

    client.close();
}

// Test connection close and reconnect
TEST_F(EchoServerTest, CloseAndReconnect) {
    // First connection
    {
        TestWebSocketClient client;
        if (!client.connect("localhost", "8080")) {
            GTEST_SKIP() << "Echo server not running on localhost:8080";
        }

        ASSERT_TRUE(client.send("First connection"));
        EXPECT_EQ(client.receive(), "First connection");
        client.close();
    }

    // Small delay to ensure cleanup
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // Second connection (reconnect)
    {
        TestWebSocketClient client;
        ASSERT_TRUE(client.connect("localhost", "8080"));

        ASSERT_TRUE(client.send("Second connection"));
        EXPECT_EQ(client.receive(), "Second connection");
        client.close();
    }
}

// Test UTF-8 encoded messages
TEST_F(EchoServerTest, Utf8MessageEcho) {
    TestWebSocketClient client;

    if (!client.connect("localhost", "8080")) {
        GTEST_SKIP() << "Echo server not running on localhost:8080";
    }

    // Test various UTF-8 characters
    std::string utf8Msg = "Hello 世界 🌍 Привет مرحبا";
    ASSERT_TRUE(client.send(utf8Msg));

    std::string response = client.receive();
    EXPECT_EQ(response, utf8Msg);

    client.close();
}

// Main function for running tests
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
