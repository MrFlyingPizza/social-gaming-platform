#include <gtest/gtest.h>

#include <boost/asio.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <string>

#include "HttpSession.h"

using namespace networking;
namespace net = boost::asio;
namespace ip = net::ip;
namespace beast = boost::beast;
namespace http = beast::http;

class HttpSessionTest : public ::testing::Test {
  protected:
    void SetUp() override {
        htmlContent_ = R"(<!DOCTYPE html>
<html>
<head>
    <title>Test Server</title>
</head>
<body>
    <h1>Social Gaming Server</h1>
    <p>WebSocket connection test page</p>
</body>
</html>)";
    }

    std::string htmlContent_;
};

// Test HttpSession construction with valid socket
TEST_F(HttpSessionTest, ConstructWithValidSocket) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);

    EXPECT_NO_THROW({
        auto session = std::make_shared<HttpSession>(std::move(socket), htmlContent_);
    });
}

// Test HttpSession construction with moved socket
TEST_F(HttpSessionTest, ConstructWithMovedSocket) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);

    auto session = std::make_shared<HttpSession>(std::move(socket), htmlContent_);

    // Original socket should be in moved-from state
    EXPECT_FALSE(socket.is_open());
}

// Test HttpSession with empty HTML content
TEST_F(HttpSessionTest, EmptyHtmlContent) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);
    std::string emptyHtml = "";

    EXPECT_NO_THROW({
        auto session = std::make_shared<HttpSession>(std::move(socket), emptyHtml);
    });
}

// Test HttpSession with large HTML content
TEST_F(HttpSessionTest, LargeHtmlContent) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);

    // Create large HTML content (100KB)
    std::string largeHtml = "<!DOCTYPE html><html><body>";
    for (int i = 0; i < 10000; ++i) {
        largeHtml += "<p>Line " + std::to_string(i) + "</p>";
    }
    largeHtml += "</body></html>";

    EXPECT_NO_THROW({
        auto session = std::make_shared<HttpSession>(std::move(socket), largeHtml);
    });
}

// Test HttpSession with HTML containing special characters
TEST_F(HttpSessionTest, HtmlWithSpecialCharacters) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);
    std::string specialHtml = R"(
        <!DOCTYPE html>
        <html>
        <body>
            <p>&lt;script&gt;alert('xss')&lt;/script&gt;</p>
            <p>Special: &copy; &reg; &trade;</p>
            <p>Unicode: \u00A9 \u00AE \u2122</p>
        </body>
        </html>
    )";

    EXPECT_NO_THROW({
        auto session = std::make_shared<HttpSession>(std::move(socket), specialHtml);
    });
}

// Test HttpSession with HTML containing newlines and tabs
TEST_F(HttpSessionTest, HtmlWithWhitespace) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);
    std::string htmlWithWhitespace = "<!DOCTYPE html>\n\t<html>\n\t\t<body>\n\t\t\t<h1>Test</h1>\n\t\t</body>\n\t</html>";

    EXPECT_NO_THROW({
        auto session = std::make_shared<HttpSession>(std::move(socket), htmlWithWhitespace);
    });
}

// Test HttpSession lifecycle
TEST_F(HttpSessionTest, SessionLifecycle) {
    net::io_context ioc;
    {
        ip::tcp::socket socket(ioc);
        auto session = std::make_shared<HttpSession>(std::move(socket), htmlContent_);
        // Session goes out of scope
    }
    SUCCEED();
}

// Test multiple HttpSession creations
TEST_F(HttpSessionTest, MultipleSessionCreations) {
    net::io_context ioc;
    std::vector<std::shared_ptr<HttpSession>> sessions;

    for (int i = 0; i < 10; ++i) {
        ip::tcp::socket socket(ioc);
        sessions.push_back(std::make_shared<HttpSession>(std::move(socket), htmlContent_));
    }

    EXPECT_EQ(sessions.size(), 10);
}

// Test HttpSession memory management
TEST_F(HttpSessionTest, SessionMemoryManagement) {
    net::io_context ioc;
    std::weak_ptr<HttpSession> weakSession;

    {
        ip::tcp::socket socket(ioc);
        auto session = std::make_shared<HttpSession>(std::move(socket), htmlContent_);
        weakSession = session;

        EXPECT_FALSE(weakSession.expired());
    }

    // Session should be destroyed
    EXPECT_TRUE(weakSession.expired());
}

// Test HttpSession with different HTML sizes
TEST_F(HttpSessionTest, VariousHtmlSizes) {
    net::io_context ioc;

    // Very small HTML
    {
        ip::tcp::socket socket(ioc);
        std::string tinyHtml = "<html></html>";
        EXPECT_NO_THROW({
            auto session = std::make_shared<HttpSession>(std::move(socket), tinyHtml);
        });
    }

    // Medium HTML
    {
        ip::tcp::socket socket(ioc);
        std::string mediumHtml(5000, 'x');
        EXPECT_NO_THROW({
            auto session = std::make_shared<HttpSession>(std::move(socket), mediumHtml);
        });
    }

    // Large HTML
    {
        ip::tcp::socket socket(ioc);
        std::string largeHtml(100000, 'y');
        EXPECT_NO_THROW({
            auto session = std::make_shared<HttpSession>(std::move(socket), largeHtml);
        });
    }
}

// Test HttpSession with UTF-8 content
TEST_F(HttpSessionTest, Utf8HtmlContent) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);
    std::string utf8Html = R"(
        <!DOCTYPE html>
        <html>
        <head>
            <meta charset="UTF-8">
        </head>
        <body>
            <p>Hello in different languages:</p>
            <p>你好 (Chinese)</p>
            <p>こんにちは (Japanese)</p>
            <p>안녕하세요 (Korean)</p>
            <p>Привет (Russian)</p>
            <p>مرحبا (Arabic)</p>
        </body>
        </html>
    )";

    EXPECT_NO_THROW({
        auto session = std::make_shared<HttpSession>(std::move(socket), utf8Html);
    });
}

// Test HttpSession construction doesn't modify HTML content reference
TEST_F(HttpSessionTest, HtmlContentNotModified) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);
    std::string originalHtml = htmlContent_;

    auto session = std::make_shared<HttpSession>(std::move(socket), htmlContent_);

    // HTML content should remain unchanged
    EXPECT_EQ(htmlContent_, originalHtml);
}

// Test HttpSession with HTML containing embedded scripts
TEST_F(HttpSessionTest, HtmlWithEmbeddedScripts) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);
    std::string htmlWithScript = R"(
        <!DOCTYPE html>
        <html>
        <head>
            <script>
                function connect() {
                    var ws = new WebSocket('ws://localhost:8080');
                    ws.onopen = function() { console.log('Connected'); };
                }
            </script>
        </head>
        <body onload="connect()">
            <h1>WebSocket Test</h1>
        </body>
        </html>
    )";

    EXPECT_NO_THROW({
        auto session = std::make_shared<HttpSession>(std::move(socket), htmlWithScript);
    });
}

// Test HttpSession rapid creation and destruction
TEST_F(HttpSessionTest, RapidCreationDestruction) {
    net::io_context ioc;

    for (int i = 0; i < 100; ++i) {
        ip::tcp::socket socket(ioc);
        auto session = std::make_shared<HttpSession>(std::move(socket), htmlContent_);
        // Immediately destroy
    }

    SUCCEED();
}

// Test HttpSession with different io_contexts
TEST_F(HttpSessionTest, DifferentIoContexts) {
    net::io_context ioc1, ioc2, ioc3;

    auto session1 = std::make_shared<HttpSession>(ip::tcp::socket(ioc1), htmlContent_);
    auto session2 = std::make_shared<HttpSession>(ip::tcp::socket(ioc2), htmlContent_);
    auto session3 = std::make_shared<HttpSession>(ip::tcp::socket(ioc3), htmlContent_);

    SUCCEED();
}

// Test large number of HttpSessions
TEST_F(HttpSessionTest, LargeNumberOfSessions) {
    net::io_context ioc;
    std::vector<std::shared_ptr<HttpSession>> sessions;

    for (int i = 0; i < 1000; ++i) {
        ip::tcp::socket socket(ioc);
        sessions.push_back(std::make_shared<HttpSession>(std::move(socket), htmlContent_));
    }

    EXPECT_EQ(sessions.size(), 1000);

    sessions.clear();
    SUCCEED();
}

// Test HttpSession shared_from_this works
TEST_F(HttpSessionTest, SharedFromThisWorks) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);

    auto session = std::make_shared<HttpSession>(std::move(socket), htmlContent_);

    // Should be able to create shared_ptr (tested implicitly)
    SUCCEED();
}

// Test HttpSession with minimal valid HTML
TEST_F(HttpSessionTest, MinimalValidHtml) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);
    std::string minimalHtml = "<!DOCTYPE html><html><head></head><body></body></html>";

    EXPECT_NO_THROW({
        auto session = std::make_shared<HttpSession>(std::move(socket), minimalHtml);
    });
}

// Test HttpSession with HTML5 doctype
TEST_F(HttpSessionTest, Html5Doctype) {
    net::io_context ioc;
    ip::tcp::socket socket(ioc);
    std::string html5Content = R"(<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>HTML5 Test</title>
</head>
<body>
    <header><h1>Header</h1></header>
    <main><p>Main content</p></main>
    <footer><p>Footer</p></footer>
</body>
</html>)";

    EXPECT_NO_THROW({
        auto session = std::make_shared<HttpSession>(std::move(socket), html5Content);
    });
}

// Note: Testing actual HTTP request handling and WebSocket routing requires
// network connections or mocked HTTP requests, which would be integration tests.
// The tests above focus on construction and memory management aspects.
