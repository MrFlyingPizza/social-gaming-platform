#ifndef LOBBY_H
#define LOBBY_H

#include <string>
#include <vector>
#include <deque>
#include "Server.h"

struct Lobby {
    std::string id;
    std::vector<networking::Connection> clients;
    std::deque<networking::Message> log;

    Lobby(std::string lobbyId) : id(std::move(lobbyId)) {}

    void addClient(networking::Connection c);
    void removeClient(networking::Connection c);
    void addMessage(const networking::Message& message);
};

#endif
