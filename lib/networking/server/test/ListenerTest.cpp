#include <gtest/gtest.h>

#include <boost/asio.hpp>
#include <string>

#include "Listener.h"

using namespace networking;
namespace net = boost::asio;
namespace ip = net::ip;

class ListenerTest : public ::testing::Test {
  protected:
    void SetUp() override {
        htmlContent_ = "<html><body><h1>Test</h1></body></html>";
    }

    std::string htmlContent_;
    static constexpr unsigned short testPort_ = 11111;
};

// Test Listener construction with valid endpoint
TEST_F(ListenerTest, ConstructorWithValidEndpoint) {
    net::io_context ioc;
    ip::tcp::endpoint endpoint{ip::make_address("127.0.0.1"), testPort_};

    EXPECT_NO_THROW({
        auto listener = std::make_shared<Listener>(ioc, endpoint, htmlContent_);
    });
}

// Test Listener construction with IPv4 loopback
TEST_F(ListenerTest, ConstructorWithLoopback) {
    net::io_context ioc;
    ip::tcp::endpoint endpoint{ip::make_address("127.0.0.1"), testPort_};

    EXPECT_NO_THROW({
        auto listener = std::make_shared<Listener>(ioc, endpoint, htmlContent_);
    });
}

// Test Listener construction with all interfaces
TEST_F(ListenerTest, ConstructorWithAllInterfaces) {
    net::io_context ioc;
    ip::tcp::endpoint endpoint{ip::make_address("0.0.0.0"), testPort_};

    EXPECT_NO_THROW({
        auto listener = std::make_shared<Listener>(ioc, endpoint, htmlContent_);
    });
}

// Test Listener starts successfully
TEST_F(ListenerTest, StartSuccessfully) {
    net::io_context ioc;
    ip::tcp::endpoint endpoint{ip::make_address("127.0.0.1"), testPort_};

    auto listener = std::make_shared<Listener>(ioc, endpoint, htmlContent_);

    EXPECT_NO_THROW(listener->start());
}

// Test Listener throws on invalid port (port 0 should work, but negative ports are invalid in
// construction)
TEST_F(ListenerTest, ConstructorWithPort0) {
    net::io_context ioc;
    ip::tcp::endpoint endpoint{ip::make_address("127.0.0.1"), 0};

    // Port 0 means "assign any available port" - should work
    EXPECT_NO_THROW({
        auto listener = std::make_shared<Listener>(ioc, endpoint, htmlContent_);
    });
}

// Test Listener with IPv6 endpoint (if system supports it)
TEST_F(ListenerTest, ConstructorWithIPv6) {
    net::io_context ioc;
    try {
        ip::tcp::endpoint endpoint{ip::make_address("::1"), testPort_};
        EXPECT_NO_THROW({
            auto listener = std::make_shared<Listener>(ioc, endpoint, htmlContent_);
        });
    } catch (const std::exception&) {
        // Skip test if IPv6 is not available
        GTEST_SKIP() << "IPv6 not available on this system";
    }
}

// Test Listener handles start before acceptor is opened (should not happen in normal use)
// This tests the error checking in start()
TEST_F(ListenerTest, DoubleStartDoesNotCrash) {
    net::io_context ioc;
    ip::tcp::endpoint endpoint{ip::make_address("127.0.0.1"), testPort_};

    auto listener = std::make_shared<Listener>(ioc, endpoint, htmlContent_);
    listener->start();

    // Starting twice should not crash (though behavior is implementation-dependent)
    EXPECT_NO_THROW(listener->start());
}

// Test Listener with empty HTML content
TEST_F(ListenerTest, EmptyHtmlContent) {
    net::io_context ioc;
    ip::tcp::endpoint endpoint{ip::make_address("127.0.0.1"), testPort_};
    std::string emptyHtml = "";

    EXPECT_NO_THROW({
        auto listener = std::make_shared<Listener>(ioc, endpoint, emptyHtml);
        listener->start();
    });
}

// Test Listener with large HTML content
TEST_F(ListenerTest, LargeHtmlContent) {
    net::io_context ioc;
    ip::tcp::endpoint endpoint{ip::make_address("127.0.0.1"), testPort_};
    std::string largeHtml(100000, 'x');  // 100KB of 'x'

    EXPECT_NO_THROW({
        auto listener = std::make_shared<Listener>(ioc, endpoint, largeHtml);
        listener->start();
    });
}

// Test Listener lifecycle - create, start, destroy
TEST_F(ListenerTest, ListenerLifecycle) {
    net::io_context ioc;
    ip::tcp::endpoint endpoint{ip::make_address("127.0.0.1"), testPort_};

    {
        auto listener = std::make_shared<Listener>(ioc, endpoint, htmlContent_);
        listener->start();
        // Listener goes out of scope
    }

    SUCCEED();  // If we get here, destructor worked properly
}

// Test Listener can be created on same port after previous one is destroyed
TEST_F(ListenerTest, ReusePortAfterDestruction) {
    net::io_context ioc1;
    ip::tcp::endpoint endpoint{ip::make_address("127.0.0.1"), testPort_};

    {
        auto listener1 = std::make_shared<Listener>(ioc1, endpoint, htmlContent_);
        listener1->start();
    }

    // First listener destroyed, try creating another on same port
    net::io_context ioc2;
    EXPECT_NO_THROW({
        auto listener2 = std::make_shared<Listener>(ioc2, endpoint, htmlContent_);
        listener2->start();
    });
}

// Test ListenerError exception contains error code information
TEST_F(ListenerTest, ListenerErrorWithErrorCode) {
    boost::system::error_code ec = boost::asio::error::address_in_use;

    ListenerError error(ec, "test reason");

    std::string errorMsg(error.what());
    EXPECT_TRUE(errorMsg.find("test reason") != std::string::npos);
}

// Test ListenerError exception with just a message
TEST_F(ListenerTest, ListenerErrorWithMessage) {
    ListenerError error("test error message");

    std::string errorMsg(error.what());
    EXPECT_EQ(errorMsg, "test error message");
}

// Test io_context integration - poll doesn't crash after listener creation
TEST_F(ListenerTest, IoContextPollAfterListenerCreation) {
    net::io_context ioc;
    ip::tcp::endpoint endpoint{ip::make_address("127.0.0.1"), testPort_};

    auto listener = std::make_shared<Listener>(ioc, endpoint, htmlContent_);
    listener->start();

    // Poll should not crash even with no connections
    EXPECT_NO_THROW(ioc.poll());
}

// Test io_context can be polled multiple times
TEST_F(ListenerTest, MultipleIoContextPolls) {
    net::io_context ioc;
    ip::tcp::endpoint endpoint{ip::make_address("127.0.0.1"), testPort_};

    auto listener = std::make_shared<Listener>(ioc, endpoint, htmlContent_);
    listener->start();

    // Multiple polls should work
    for (int i = 0; i < 10; ++i) {
        EXPECT_NO_THROW(ioc.poll());
    }
}

// Test listener with very high port number
TEST_F(ListenerTest, HighPortNumber) {
    net::io_context ioc;
    ip::tcp::endpoint endpoint{ip::make_address("127.0.0.1"), 65000};

    EXPECT_NO_THROW({
        auto listener = std::make_shared<Listener>(ioc, endpoint, htmlContent_);
        listener->start();
    });
}

// Test multiple listeners on different ports
TEST_F(ListenerTest, MultipleListenersDifferentPorts) {
    net::io_context ioc;

    auto listener1 = std::make_shared<Listener>(
        ioc, ip::tcp::endpoint{ip::make_address("127.0.0.1"), 12001}, htmlContent_);

    auto listener2 = std::make_shared<Listener>(
        ioc, ip::tcp::endpoint{ip::make_address("127.0.0.1"), 12002}, htmlContent_);

    EXPECT_NO_THROW({
        listener1->start();
        listener2->start();
    });
}
