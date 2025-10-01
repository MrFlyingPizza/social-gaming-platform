#ifndef NETWORKING_LOBBY_H
#define NETWORKING_LOBBY_H

#include "Server.h"
#include <string>
#include <vector>
#include <algorithm>

namespace networking {

struct Lobby {
    std::string id;
    std::vector<Connection> clients;
    std::string log = "";

    Lobby() = default;
    Lobby(std::string lobbyId) : id(std::move(lobbyId)) {}

    void addClient(Connection c);

    bool removeClient(Connection c);

    void appendMessage(const std::string& msg);

    void clearLog();
};

}   // namespace networking

#endif
