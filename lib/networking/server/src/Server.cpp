#include "Server.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <thread>
#include <vector>

#include "Listener.h"
#include "Session.h"

namespace networking {

// Default HTML path
static const std::string DEFAULT_HTML_PATH = "lib/networking/web-client/resources/index.html";

Server::Server(std::string_view address, unsigned short port)
    : Server(address, port, DEFAULT_HTML_PATH) {}

Server::Server(std::string_view address, unsigned short port, std::string_view htmlPath)
    : ioc{},
      htmlContent_(loadHtmlFile(htmlPath)),
      listener(std::make_shared<Listener>(ioc, ip::tcp::endpoint{ip::make_address(address), port},
                                          htmlContent_)) {
    listener->start();
}

void Server::update() {
    ioc.poll();
}

std::string Server::loadHtmlFile(std::string_view path) {
    std::ifstream file(path.data());
    if (!file) {
        throw std::runtime_error("Cannot open HTML file: " + std::string(path));
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

}  // namespace networking


