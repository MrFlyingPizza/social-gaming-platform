#pragma once

#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/websocket.hpp>
#include <memory>
#include <string>

namespace beast = boost::beast;
namespace net = boost::asio;
namespace ip = net::ip;
namespace http = beast::http;
namespace websocket = beast::websocket;

namespace networking {

/**
 * Handles initial HTTP requests and routes to either:
 * - WebSocket upgrade (creates Session)
 * - HTML file serving
 */
class HttpSession : public std::enable_shared_from_this<HttpSession> {
  public:
    /**
     * Creates an HTTP session with the given socket and HTML content
     * @param socket The TCP socket for this connection
     * @param htmlContent Reference to the HTML content to serve
     */
    HttpSession(ip::tcp::socket socket, const std::string& htmlContent);

    /**
     * Starts the HTTP session by reading the request
     */
    void run();

  private:
    /**
     * Asynchronously reads the HTTP request
     */
    void doRead();

    /**
     * Handles the received HTTP request
     * Routes to WebSocket upgrade or static file serving
     */
    void handleRequest();

    /**
     * Serves a static file from the web-client directory
     * @param path The requested file path
     */
    void serveStaticFile(const std::string& path);

    /**
     * Determines MIME type based on file extension
     * @param path The file path
     * @return MIME type string
     */
    std::string getMimeType(const std::string& path);

    /**
     * Send a 404 Not Found response
     */
    void send404();

    ip::tcp::socket socket_;
    beast::flat_buffer buffer_;
    http::request<http::string_body> req_;
    const std::string& htmlContent_;
};

}  // namespace networking
