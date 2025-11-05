#ifndef NETWORKING_SERVER_H
#define NETWORKING_SERVER_H

#include <memory>
#include <string>
#include <string_view>

#include "Listener.h"

namespace networking {

/**
 * Asynchronous server that only updates on demand.
 */
class Server {
    net::io_context ioc;
    std::string htmlContent_;
    std::shared_ptr<Listener> listener;

  public:
    /**
     * Creates a server with the given address and port.
     * Starts listening as soon as it is constructed.
     * Uses default HTML path.
     */
    Server(std::string_view, unsigned short);

    /**
     * Creates a server with the given address, port, and HTML file path.
     * Starts listening as soon as it is constructed.
     */
    Server(std::string_view address, unsigned short port, std::string_view htmlPath);

    /**
     * Handle ready connections and messages
     */
    void update();

  private:
    /**
     * Loads HTML file from the given path
     * @param path Path to HTML file
     * @return Contents of the HTML file
     * @throws std::runtime_error if file cannot be opened
     */
    std::string loadHtmlFile(std::string_view path);
};

}  // namespace networking

#endif  // NETWORKING_SERVER_H
