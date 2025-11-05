#ifndef NETWORKING_LISTENER_H
#define NETWORKING_LISTENER_H

#include <boost/asio/strand.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <memory>
#include <string>

namespace beast = boost::beast;
namespace net = boost::asio;
namespace ip = net::ip;

namespace networking {

class ListenerError : public std::runtime_error {
  public:
    /**
     * Creates a new listener error with the error code indicating the error and a descriptive
     * message.
     */
    ListenerError(const boost::system::error_code&, const std::string_view);
    /**
     * Creates a new listener error with a message describing the error.
     */
    ListenerError(const std::string&);
};

class Listener : public std::enable_shared_from_this<Listener> {
    net::io_context& ioc;
    ip::tcp::acceptor acceptor;
    const std::string& htmlContent_;

  public:
    /**
     * Binds and starts listening from the given endpoint in the given io context.
     * @param ioc The I/O context to use
     * @param endpoint The endpoint to bind to
     * @param htmlContent Reference to HTML content to serve
     */
    Listener(net::io_context& ioc, ip::tcp::endpoint endpoint, const std::string& htmlContent);
    /**
     * Start handling connections.
     */
    void start();
    /**
     * Try to accept a connection if there is one.
     */
    void doAccept();
    /**
     * Handle accept.
     */
    void onAccept(boost::system::error_code, ip::tcp::socket);
};

}  // namespace networking

#endif  // NETWORKING_LISTENER_H
