#ifndef NETWORKING_LOBBY_H
#define NETWORKING_LOBBY_H

#include <algorithm>
#include <string>
#include <vector>

#include "Server.h"

namespace networking {
using Connection = size_t;
struct Lobby {
    size_t id = 0;
    std::string name;
    std::vector<Connection> clients;
    std::string log = "";

    Lobby() = default;
    Lobby(size_t lobbyId, std::string lobbyName) : id(lobbyId), name(std::move(lobbyName)) {}

    void addClient(Connection c);

    bool removeClient(Connection c);

    void appendMessage(const std::string& msg);

    void clearLog();

    const std::string& getName() const;
};

}  // namespace networking

#endif
