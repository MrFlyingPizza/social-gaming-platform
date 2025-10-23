#include "Server.h"

#include <thread>
#include <vector>

namespace networking {

Server::Server(std::string_view address, unsigned short port, unsigned short thread_count)
    : thread_count(thread_count),
      ioc{thread_count},
      listener(
          std::make_shared<Listener>(ioc, ip::tcp::endpoint{ip::make_address(address), port})) {}

void Server::start() {
    std::vector<std::thread> threads;

    listener->start();

    threads.reserve(thread_count - 1);
    for (auto i = thread_count - 1; i > 0; --i) {
        threads.emplace_back([this] { ioc.run(); });
    }
    ioc.run();
}

}  // namespace networking
