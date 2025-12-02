#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

// Include the SocialGaming parser
#include "Parser/Parse.h"
#include "Parser/Spec.h"
#include "Parser/Parse.h"
#include "Parser/Spec.h"

namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = net::ip::tcp;

// Read entire file into a string
std::string readFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        std::cerr << "Error: Could not open file: " << path << "\n";
        return "";
    }
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

// WebSocket session - handles a single WebSocket connection
class WebSocketSession : public std::enable_shared_from_this<WebSocketSession> {
  public:
    explicit WebSocketSession(tcp::socket socket)
        : ws_(std::move(socket)),
          id_(nextId_++),
          isInitialMessage_(true)  // not required for message handling
          ,
          expectingBinaryData_(false)  // not required for message handling
    {}

    // Accept the websocket handshake
    void run(http::request<http::string_body> req) {
        ws_.async_accept(req, [self = shared_from_this()](beast::error_code ec) {
            if (ec) {
                std::cerr << "WebSocket accept error: " << ec.message() << "\n";
                return;
            }
            std::cout << "WebSocket connection opened (ID: " << self->id_ << ")\n";
            self->doRead();
        });
    }

  private:
    void doRead() {
        ws_.async_read(buffer_, [self = shared_from_this()](beast::error_code ec,
                                                            std::size_t bytes) {
            if (ec) {
                if (ec != websocket::error::closed) {
                    std::cerr << "WebSocket read error: " << ec.message() << "\n";
                }
                std::cout << "WebSocket connection closed (ID: " << self->id_ << ")\n";
                return;
            }

            // Get the message
            std::string message = beast::buffers_to_string(self->buffer_.data());

            // Handle initial message (must be JOIN or CREATE)
            if (self->isInitialMessage_) {
                std::cout << "Initial message received (ID: " << self->id_ << "): " << message
                          << "\n";

                // Check for JOIN command
                if (message.rfind("JOIN ", 0) == 0) {
                    std::string gameId = message.substr(5);
                    std::cout << "JOIN command. Game ID: '" << gameId
                              << "' (length: " << gameId.length() << ")\n";

                    // Validate game ID length (must be at least 4 characters)
                    if (gameId.length() < 4) {
                        std::cout << "Invalid Game ID: too short\n";
                        self->ws_.async_close(websocket::close_reason(websocket::close_code::normal,
                                                                      "Invalid Game ID"),
                                              [self](beast::error_code ec) {});
                        return;
                    }

                    std::cout << "Valid Game ID. Echoing JOIN message.\n";
                    self->isInitialMessage_ = false;
                    self->doWrite();
                    return;
                }
                // Check for CREATE command
                else if (message == "CREATE") {
                    std::cout << "CREATE command detected. Expecting binary file data next.\n";
                    self->expectingBinaryData_ = true;
                    self->isInitialMessage_ = false;

                    // Don't echo yet, wait for binary data
                    self->buffer_.consume(self->buffer_.size());
                    self->doRead();
                    return;
                }
                // Any other initial message is unexpected
                else {
                    std::cout << "Unexpected initial message: " << message << "\n";
                    self->ws_.async_close(websocket::close_reason(websocket::close_code::normal,
                                                                  "Unexpected Message"),
                                          [self](beast::error_code ec) {});
                    return;
                }
            }
            // Handle binary data after CREATE
            else if (self->expectingBinaryData_) {
                std::cout << "Received binary data (" << bytes << " bytes)\n";

                // Convert buffer to string for parsing
                std::string gameFileData = beast::buffers_to_string(self->buffer_.data());

                try {
                    // Parse the game file
                    parser::GameSpec spec;
                    parser::Parse(gameFileData, spec).parse();
                    std::cout << "Successfully parsed game specification\n";
                    std::cout << "Constants: " << spec.constants.size() << " entries\n";
                } catch (const std::exception& e) {
                    std::cerr << "Error parsing game file: " << e.what() << "\n";
                }

                self->expectingBinaryData_ = false;

                // Clear buffer and send "CREATE" response
                self->buffer_.consume(self->buffer_.size());
                self->ws_.text(true);
                self->ws_.async_write(net::buffer("CREATE"),
                                      [self](beast::error_code ec, std::size_t) {
                                          if (ec) {
                                              std::cerr << "Write error: " << ec.message() << "\n";
                                              return;
                                          }
                                          self->doRead();
                                      });
                return;
            }
            // Handle regular messages (echo)
            else {
                std::cout << "Message received (ID: " << self->id_ << "): " << message << "\n";
                self->doWrite();
            }
        });
    }

    void doWrite() {
        ws_.text(ws_.got_text());
        ws_.async_write(buffer_.data(),
                        [self = shared_from_this()](beast::error_code ec, std::size_t bytes) {
                            if (ec) {
                                std::cerr << "WebSocket write error: " << ec.message() << "\n";
                                return;
                            }

                            // Clear buffer and continue reading
                            self->buffer_.consume(self->buffer_.size());
                            self->doRead();
                        });
    }

    websocket::stream<tcp::socket> ws_;
    beast::flat_buffer buffer_;
    size_t id_;
    bool isInitialMessage_;
    bool expectingBinaryData_;
    static size_t nextId_;
};

size_t WebSocketSession::nextId_ = 1;

// HTTP session - handles initial HTTP request and upgrades to WebSocket
class HttpSession : public std::enable_shared_from_this<HttpSession> {
  public:
    HttpSession(tcp::socket socket, const std::string& htmlContent)
        : socket_(std::move(socket)), htmlContent_(htmlContent) {}

    void run() {
        doRead();
    }

  private:
    void doRead() {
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

    void handleRequest() {
        // Check if this is a WebSocket upgrade request
        if (websocket::is_upgrade(req_)) {
            // Create a WebSocket session and transfer the socket
            std::make_shared<WebSocketSession>(std::move(socket_))->run(std::move(req_));
            return;
        }

        // Otherwise, serve the HTML file
        http::response<http::string_body> res{http::status::ok, req_.version()};
        res.set(http::field::server, "Echo WebSocket Server");
        res.set(http::field::content_type, "text/html");
        res.keep_alive(req_.keep_alive());
        res.body() = htmlContent_;
        res.prepare_payload();

        // Send the response
        http::async_write(socket_, res,
                          [self = shared_from_this()](beast::error_code ec, std::size_t bytes) {
                              if (ec) {
                                  std::cerr << "HTTP write error: " << ec.message() << "\n";
                              }
                              self->socket_.shutdown(tcp::socket::shutdown_send, ec);
                          });
    }

    tcp::socket socket_;
    beast::flat_buffer buffer_;
    http::request<http::string_body> req_;
    const std::string& htmlContent_;
};

// Listener - accepts incoming connections
class Listener : public std::enable_shared_from_this<Listener> {
  public:
    Listener(net::io_context& ioc, tcp::endpoint endpoint, const std::string& htmlContent)
        : ioc_(ioc), acceptor_(ioc), htmlContent_(htmlContent) {
        beast::error_code ec;

        // Open the acceptor
        acceptor_.open(endpoint.protocol(), ec);
        if (ec) {
            std::cerr << "Error opening acceptor: " << ec.message() << "\n";
            return;
        }

        // Allow address reuse
        acceptor_.set_option(net::socket_base::reuse_address(true), ec);
        if (ec) {
            std::cerr << "Error setting socket option: " << ec.message() << "\n";
            return;
        }

        // Bind to the server address
        acceptor_.bind(endpoint, ec);
        if (ec) {
            std::cerr << "Error binding: " << ec.message() << "\n";
            return;
        }

        // Start listening for connections
        acceptor_.listen(net::socket_base::max_listen_connections, ec);
        if (ec) {
            std::cerr << "Error listening: " << ec.message() << "\n";
            return;
        }

        std::cout << "Echo server listening on " << endpoint << "\n";
    }

    void run() {
        doAccept();
    }

  private:
    void doAccept() {
        acceptor_.async_accept(
            [self = shared_from_this()](beast::error_code ec, tcp::socket socket) {
                if (ec) {
                    std::cerr << "Accept error: " << ec.message() << "\n";
                } else {
                    // Create the HTTP session and run it
                    std::make_shared<HttpSession>(std::move(socket), self->htmlContent_)->run();
                }

                // Accept another connection
                self->doAccept();
            });
    }

    net::io_context& ioc_;
    tcp::acceptor acceptor_;
    const std::string& htmlContent_;
};

int main(int argc, char* argv[]) {
    try {
        // Parse command line arguments
        if (argc > 3) {
            std::cerr << "Usage: " << argv[0] << " [port] [html_file]\n"
                      << "  port: Port number (default: 8080)\n"
                      << "  html_file: Path to HTML file (default: index.html in same directory)\n";
            return 1;
        }

        unsigned short port = 8080;
        std::string htmlPath = "index.html";

        if (argc >= 2) {
            port = static_cast<unsigned short>(std::atoi(argv[1]));
        }

        if (argc >= 3) {
            htmlPath = argv[2];
        }

        std::cout << "Starting echo server on port " << port << "\n";
        std::cout << "Serving HTML from: " << htmlPath << "\n";

        // Load the HTML file
        std::string htmlContent = readFile(htmlPath);
        if (htmlContent.empty()) {
            std::cerr << "Error: HTML file is empty or could not be read\n";
            return 1;
        }

        // Create the I/O context
        net::io_context ioc{1};

        // Create and launch the listener
        auto listener =
            std::make_shared<Listener>(ioc, tcp::endpoint{tcp::v4(), port}, htmlContent);
        listener->run();

        // Run the I/O service
        std::cout << "Server started. Press Ctrl+C to stop.\n";
        ioc.run();

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
