#include "Server.h"

#include <iostream>

namespace networking {
void Server::handleConnection(beast::error_code ec, ip::tcp::socket socket) {
    std::cout << "Handled connection: " << ec << std::endl;
}

Server::Server(net::io_context& ioc, ip::tcp::endpoint endpoint) : ioc(ioc), acceptor(ioc) {
    acceptor.async_accept(ioc, handleConnection);
}
}  // namespace networking