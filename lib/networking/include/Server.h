#include <memory>
#include <string_view>

#include "Listener.h"

namespace networking {

/**
 * Asynchronous server that only updates on demand.
 */
class Server {
    net::io_context ioc;
    std::shared_ptr<Listener> listener;

  public:
    /**
     * Creates a server with the given address and port.
     * Starts listening as soon as it is constructed.
     */
    Server(std::string_view, unsigned short);

    /**
     * Handle ready connections and messages
     */
    void update();
};

}  // namespace networking
