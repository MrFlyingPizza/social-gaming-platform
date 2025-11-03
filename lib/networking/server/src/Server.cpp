#include "Server.h"

#include <thread>
#include <vector>

namespace networking {

Server::Server(std::string_view address, unsigned short port)
    : ioc{},
      listener(
          std::make_shared<Listener>(ioc, ip::tcp::endpoint{ip::make_address(address), port})) {
    listener->start();
}

void Server::update() {
    ioc.poll();
}

}  // namespace networking
