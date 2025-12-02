#include <gtest/gtest.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <thread>

#include "Server.h"

using namespace networking;
namespace fs = std::filesystem;

class ServerTest : public ::testing::Test {
  protected:
    void SetUp() override {
        // Create a temporary HTML file for testing
        testHtmlPath_ = "test_index.html";
        std::ofstream htmlFile(testHtmlPath_);
        htmlFile << "<html><body><h1>Test Server</h1></body></html>";
        htmlFile.close();
    }

    void TearDown() override {
        // Clean up temporary HTML file
        if (fs::exists(testHtmlPath_)) {
            fs::remove(testHtmlPath_);
        }
    }

    std::string testHtmlPath_;
    static constexpr unsigned short testPort_ = 9999;
};

// Test Server constructor with default HTML path (should throw if file doesn't exist)
TEST_F(ServerTest, ConstructorWithDefaultPathThrows) {
    // Default path "tools/web-client/index.html" likely doesn't exist in test environment
    EXPECT_THROW({ Server server("127.0.0.1", testPort_); }, std::runtime_error);
}

// Test Server constructor with custom HTML path
TEST_F(ServerTest, ConstructorWithCustomPath) {
    EXPECT_NO_THROW({
        Server server("127.0.0.1", testPort_, testHtmlPath_);
        // Server should be created and listening
    });
}

// Test Server constructor with valid address formats
TEST_F(ServerTest, ConstructorWithIPv4Address) {
    EXPECT_NO_THROW({
        Server server("127.0.0.1", testPort_, testHtmlPath_);
        // Server listens on localhost IPv4
    });
}

// Test Server constructor with all interfaces
TEST_F(ServerTest, ConstructorWithAllInterfaces) {
    EXPECT_NO_THROW({
        Server server("0.0.0.0", testPort_, testHtmlPath_);
        // Server listens on all interfaces
    });
}

// Test Server constructor with invalid address
TEST_F(ServerTest, ConstructorWithInvalidAddress) {
    EXPECT_THROW({ Server server("999.999.999.999", testPort_, testHtmlPath_); },
                 std::exception);
}

// Test Server constructor with missing HTML file
TEST_F(ServerTest, ConstructorWithMissingHtmlFile) {
    EXPECT_THROW({ Server server("127.0.0.1", testPort_, "nonexistent.html"); },
                 std::runtime_error);
}

// Test Server constructor with empty HTML file path
TEST_F(ServerTest, ConstructorWithEmptyHtmlPath) {
    EXPECT_THROW({ Server server("127.0.0.1", testPort_, ""); }, std::runtime_error);
}

// Test Server update() doesn't crash
TEST_F(ServerTest, UpdateDoesNotCrash) {
    Server server("127.0.0.1", testPort_, testHtmlPath_);

    // Should be able to call update multiple times without crashing
    EXPECT_NO_THROW({
        server.update();
        server.update();
        server.update();
    });
}

// Test Server handles multiple update calls
TEST_F(ServerTest, MultipleUpdateCalls) {
    Server server("127.0.0.1", testPort_, testHtmlPath_);

    // Call update 100 times to simulate game loop
    for (int i = 0; i < 100; ++i) {
        EXPECT_NO_THROW(server.update());
    }
}

// Test Server lifecycle - create, update, destroy
TEST_F(ServerTest, ServerLifecycle) {
    {
        Server server("127.0.0.1", testPort_, testHtmlPath_);
        server.update();
        // Server should be destroyed cleanly when going out of scope
    }
    SUCCEED();  // If we get here, destructor worked properly
}

// Test Server can be created on different ports
TEST_F(ServerTest, MultiplePortsSequentially) {
    {
        Server server1("127.0.0.1", 10001, testHtmlPath_);
        server1.update();
    }
    {
        Server server2("127.0.0.1", 10002, testHtmlPath_);
        server2.update();
    }
    SUCCEED();
}

// Test Server error message contains file path on missing file
TEST_F(ServerTest, ErrorMessageContainsFilePath) {
    try {
        Server server("127.0.0.1", testPort_, "missing_file.html");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& e) {
        std::string errorMsg(e.what());
        EXPECT_TRUE(errorMsg.find("missing_file.html") != std::string::npos)
            << "Error message should contain file path. Got: " << errorMsg;
    }
}

// Test HTML file is loaded correctly (implicitly tested by not throwing)
TEST_F(ServerTest, HtmlFileLoadedSuccessfully) {
    // Create HTML file with specific content
    std::string specificContent = "<html><body>Specific Test Content</body></html>";
    std::ofstream file(testHtmlPath_);
    file << specificContent;
    file.close();

    EXPECT_NO_THROW({
        Server server("127.0.0.1", testPort_, testHtmlPath_);
        // If construction succeeds, HTML was loaded
    });
}

// Test Server with large HTML file
TEST_F(ServerTest, LargeHtmlFile) {
    // Create a large HTML file (1MB)
    std::ofstream file(testHtmlPath_);
    for (int i = 0; i < 10000; ++i) {
        file << "<p>This is line " << i << " of the HTML file.</p>\n";
    }
    file.close();

    EXPECT_NO_THROW({
        Server server("127.0.0.1", testPort_, testHtmlPath_);
        server.update();
    });
}

// Test Server with empty HTML file
TEST_F(ServerTest, EmptyHtmlFile) {
    // Create an empty HTML file
    std::ofstream file(testHtmlPath_);
    file.close();

    EXPECT_NO_THROW({
        Server server("127.0.0.1", testPort_, testHtmlPath_);
        server.update();
    });
}

// Test Server handles special characters in HTML
TEST_F(ServerTest, HtmlWithSpecialCharacters) {
    std::ofstream file(testHtmlPath_);
    file << "<html><body>&lt;script&gt;alert('test')&lt;/script&gt; Special: "
            "\u00A9\u00AE\u2122</body></html>";
    file.close();

    EXPECT_NO_THROW({
        Server server("127.0.0.1", testPort_, testHtmlPath_);
        server.update();
    });
}
