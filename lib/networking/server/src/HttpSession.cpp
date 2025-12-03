#include "HttpSession.h"

#include <fstream>
#include <iostream>
#include <sstream>

#include "Session.h"

namespace networking {

// Base directory for static files
static const std::string WEB_CLIENT_DIR = "lib/networking/web-client/resources/";

HttpSession::HttpSession(ip::tcp::socket socket, const std::string& htmlContent)
    : socket_(std::move(socket)), htmlContent_(htmlContent) {}

void HttpSession::run() {
    doRead();
}

void HttpSession::doRead() {
    req_ = {};
    http::async_read(socket_, buffer_, req_,
                     [self = shared_from_this()](beast::error_code ec, std::size_t bytes) {
                         if (ec) {
                             if (ec != http::error::end_of_stream) {
                                 std::cerr << "HTTP read error: " << ec.message() << "\n";
                             }
                             return;
                         }
                         self->handleRequest();
                     });
}

void HttpSession::handleRequest() {
    // Check if this is a WebSocket upgrade request
    if (websocket::is_upgrade(req_)) {
        std::cout << "WebSocket upgrade requested\n";
        // Create a WebSocket session and transfer the socket
        std::make_shared<session::Session>(std::move(socket_))->run(std::move(req_));
        return;
    }

    // Get the requested path
    std::string path = std::string(req_.target());
    std::cout << "HTTP request for: " << path << "\n";

    // If root path, serve index.html
    if (path == "/" || path == "/index.html") {
        std::cout << "Serving index.html from memory\n";
        http::response<http::string_body> res{http::status::ok, req_.version()};
        res.set(http::field::server, "Social Gaming Server");
        res.set(http::field::content_type, "text/html");
        res.keep_alive(req_.keep_alive());
        res.body() = htmlContent_;
        res.prepare_payload();

        http::async_write(socket_, res,
                          [self = shared_from_this()](beast::error_code ec, std::size_t bytes) {
                              if (ec) {
                                  std::cerr << "HTTP write error: " << ec.message() << "\n";
                              }
                              self->socket_.shutdown(ip::tcp::socket::shutdown_send, ec);
                          });
        return;
    }

    // Otherwise, serve static file from disk
    serveStaticFile(path);
}

void HttpSession::serveStaticFile(const std::string& requestPath) {
    // Remove leading slash
    std::string path = requestPath;
    if (!path.empty() && path[0] == '/') {
        path = path.substr(1);
    }

    // Construct full file path
    std::string filePath = WEB_CLIENT_DIR + path;

    // Security: prevent directory traversal
    if (filePath.find("..") != std::string::npos) {
        std::cerr << "Security: Directory traversal attempt blocked: " << filePath << "\n";
        send404();
        return;
    }

    // Try to open and read the file
    std::ifstream file(filePath, std::ios::binary);
    if (!file) {
        std::cerr << "File not found: " << filePath << "\n";
        send404();
        return;
    }

    // Read file content
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();

    std::cout << "Serving static file: " << filePath << " (" << content.size() << " bytes)\n";

    // Create response
    http::response<http::string_body> res{http::status::ok, req_.version()};
    res.set(http::field::server, "Social Gaming Server");
    res.set(http::field::content_type, getMimeType(filePath));
    res.keep_alive(req_.keep_alive());
    res.body() = content;
    res.prepare_payload();

    // Send response
    http::async_write(socket_, res,
                      [self = shared_from_this()](beast::error_code ec, std::size_t bytes) {
                          if (ec) {
                              std::cerr << "HTTP write error: " << ec.message() << "\n";
                          }
                          self->socket_.shutdown(ip::tcp::socket::shutdown_send, ec);
                      });
}

std::string HttpSession::getMimeType(const std::string& path) {
    // Find file extension
    size_t dotPos = path.find_last_of('.');
    if (dotPos == std::string::npos) {
        return "application/octet-stream";
    }

    std::string ext = path.substr(dotPos);

    // Map common extensions to MIME types
    if (ext == ".html" || ext == ".htm")
        return "text/html";
    if (ext == ".js")
        return "application/javascript";
    if (ext == ".mjs")
        return "application/javascript";
    if (ext == ".css")
        return "text/css";
    if (ext == ".json")
        return "application/json";
    if (ext == ".png")
        return "image/png";
    if (ext == ".jpg" || ext == ".jpeg")
        return "image/jpeg";
    if (ext == ".gif")
        return "image/gif";
    if (ext == ".svg")
        return "image/svg+xml";
    if (ext == ".ico")
        return "image/x-icon";
    if (ext == ".txt")
        return "text/plain";
    if (ext == ".wasm")
        return "application/wasm";

    return "application/octet-stream";
}

void HttpSession::send404() {
    std::cout << "Sending 404 Not Found\n";

    http::response<http::string_body> res{http::status::not_found, req_.version()};
    res.set(http::field::server, "Social Gaming Server");
    res.set(http::field::content_type, "text/html");
    res.keep_alive(req_.keep_alive());
    res.body() = R"(
<!DOCTYPE html>
<html>
<head>
    <title>404 Not Found</title>
</head>
<body>
    <h1>404 Not Found</h1>
    <p>The requested resource was not found on this server.</p>
</body>
</html>
)";
    res.prepare_payload();

    http::async_write(socket_, res,
                      [self = shared_from_this()](beast::error_code ec, std::size_t bytes) {
                          if (ec) {
                              std::cerr << "HTTP write error: " << ec.message() << "\n";
                          }
                          self->socket_.shutdown(ip::tcp::socket::shutdown_send, ec);
                      });
}

}  // namespace networking
