#include <memory>
#include <string_view>

#include "Listener.h"

namespace networking {
class Server {
    const unsigned int thread_count;
    net::io_context ioc;
    std::shared_ptr<Listener> listener;

  public:
    /**
     * Creates a server with the given address and port and thread count.
     */
    Server(std::string_view, unsigned short, unsigned short);

    /**
     * Start the server
     */
    void start();
};
}  // namespace networking
