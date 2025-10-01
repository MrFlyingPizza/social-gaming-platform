#include "Lobby.h"
#include <algorithm>

void Lobby::addClient(networking::Connection c) {
    clients.push_back(c);
}

void Lobby::removeClient(networking::Connection c) {
    auto it = std::remove(clients.begin(), clients.end(), c);
    clients.erase(it, clients.end());
}

void Lobby::addMessage(const networking::Message& message) {
    log.push_back(message);
}
