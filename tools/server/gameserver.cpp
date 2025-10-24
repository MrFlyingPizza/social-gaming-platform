#include <iostream>

#include "Server.h"

static const std::string LOCAL_HOST("0.0.0.0");
static const unsigned short PORT = 8080;

int main(int argc, char* argv[]) {
    std::cout << "Print from gameserver.cpp" << std::endl;

    auto server = networking::Server(LOCAL_HOST, PORT);

    bool running = true;
    /**
     * Main game loop
     */
    while (running) {
        server.update();
    }
}