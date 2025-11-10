#include <iostream>
#include <string>

#include "Server.h"

// Default configuration
static const std::string DEFAULT_HOST = "0.0.0.0";
static const unsigned short DEFAULT_PORT = 8080;
static const std::string DEFAULT_HTML = "tools/web-client/index.html";

int main(int argc, char* argv[]) {
    // Parse command-line arguments
    std::string host = DEFAULT_HOST;
    unsigned short port = DEFAULT_PORT;
    std::string htmlPath = DEFAULT_HTML;

    if (argc >= 2) {
        port = static_cast<unsigned short>(std::atoi(argv[1]));
    }
    if (argc >= 3) {
        htmlPath = argv[2];
    }

    std::cout << "========================================\n";
    std::cout << "Social Gaming Server\n";
    std::cout << "========================================\n";
    std::cout << "  Address: " << host << "\n";
    std::cout << "  Port: " << port << "\n";
    std::cout << "  HTML: " << htmlPath << "\n";
    std::cout << "========================================\n";

    try {
        networking::Server server(host, port, htmlPath);

        std::cout << "Server started successfully!\n";
        std::cout << "Open http://localhost:" << port << " in your browser\n";
        std::cout << "Press Ctrl+C to stop the server\n\n";

        bool running = true;
        /**
         * Main game loop
         */
        while (running) {
            server.update();
        }
    } catch (const std::exception& e) {
        std::cerr << "Server error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}