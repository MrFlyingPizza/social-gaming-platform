#include "Lobby.h"

namespace networking {

void Lobby::addClient(Connection c) {
    clients.push_back(c);
}

void Lobby::removeClient(Connection c) {
    clients.erase(std::remove(clients.begin(), clients.end(), c), clients.end());
}

void Lobby::appendMessage(const std::string& msg) {
    log += msg + "\n";
}

void Lobby::clearLog() {
    log.clear();
}

} // namespace networking
