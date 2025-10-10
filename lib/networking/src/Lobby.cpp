#include "Lobby.h"

#include <algorithm>
#include <sstream>

namespace networking {

void Lobby::addClient(Connection c) {
    clients.push_back(c);
}

bool Lobby::removeClient(Connection c) {
    auto it = std::find(clients.begin(), clients.end(), c);
    if (it != clients.end()) {
        clients.erase(it);
        return true;
    }
    return false;
}

void Lobby::appendMessage(const std::string& msg) {
    std::ostringstream oss;
    oss << log << msg << '\n';
    log = oss.str();
}

void Lobby::clearLog() {
    log.clear();
}

const std::string& Lobby::getName() const {
    return name;
}

}  // namespace networking
