#ifndef NETWORKING_LOBBY_H
#define NETWORKING_LOBBY_H

#include "Server.h"
#include <string>
#include <vector>
#include <algorithm>

namespace networking {

struct Lobby {
    std::vector<Connection> clients;
    std::string log;

    void addClient(Connection c);

    void removeClient(Connection c);

    void appendMessage(const std::string& msg);

    void clearLog();
};

}   // namespace networking

#endif
