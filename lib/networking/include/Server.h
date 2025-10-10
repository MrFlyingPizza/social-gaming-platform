#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>

namespace net = boost::asio;
namespace ip = net::ip;
namespace beast = boost::beast;
namespace websocket = beast::websocket;

namespace networking {
const auto LOCAL_HOST = ip::make_address("0.0.0.0");
const auto PORT = 8080;
class Server {
    net::io_context& ioc;
    ip::tcp::acceptor acceptor;
    Server(net::io_context& ioc, ip::tcp::endpoint endpoint);
    void handleConnection(beast::error_code ec, ip::tcp::socket socket);
};
}  // namespace networking
