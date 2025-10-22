/////////////////////////////////////////////////////////////////////////////
//                         Single Threaded Networking
//
// This file is distributed under the MIT License. See the LICENSE file
// for details.
/////////////////////////////////////////////////////////////////////////////

#include <unistd.h>

#include <algorithm>
#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "Lobby.h"
#include "Server.h"

using networking::Connection;
using networking::Message;
using networking::Server;

std::vector<Connection> clients;
std::unordered_map<size_t, networking::Lobby> lobbies;
std::unordered_map<Connection, size_t, networking::ConnectionHash> clientLobbyMap;
size_t nextLobbyId = 1;

void onConnect(Connection c) {
    std::cout << "New connection found: " << c.id << "\n";
    clients.push_back(c);
}

void onDisconnect(Connection c) {
    std::cout << "Connection lost: " << c.id << "\n";
    auto eraseBegin = std::remove(clients.begin(), clients.end(), c);
    clients.erase(eraseBegin, clients.end());

    auto it = clientLobbyMap.find(c);
    if (it != clientLobbyMap.end()) {
        size_t lobbyId = it->second;
        if (lobbies.find(lobbyId) != lobbies.end()) {
            lobbies[lobbyId].removeClient(c);
        }
        clientLobbyMap.erase(it);
    }
}

struct MessageResult {
    std::deque<Message> messages;
    bool shouldShutdown;
};

MessageResult processMessages(Server& server, const std::deque<Message>& incoming) {
    std::deque<Message> serverMessages;
    bool quit = false;
    for (const auto& message : incoming) {
        if (message.text == "quit") {
            server.disconnect(message.connection);

        } else if (message.text == "shutdown") {
            std::cout << "Shutting down.\n";
            quit = true;

        }

        else if (message.text == "list commands") {
            std::ostringstream response;
            response << "Available commands:\n"
                     << "  create &lt;lobby_name&gt; - Create a new lobby and join it\n"
                     << "  exit - Exit your currently joined lobby\n"
                     << "  join &lt;lobby_id&gt; - Join an existing lobby\n"
                     << "  list commands - Show this list of commands\n"
                     << "  list lobbies - Show all available lobbies\n"
                     << "  quit - Disconnect from the server\n";
            serverMessages.push_back({message.connection, response.str()});
        }

        else if (message.text == "list lobbies") {
            std::ostringstream response;

            if (lobbies.empty()) {
                response << "No lobbies available.\n";
            } else {
                response << "Available lobbies:\n";
                for (const auto& [lobbyId, lobby] : lobbies) {
                    response << "  [" << lobbyId << "] " << lobby.getName() << " ("
                             << lobby.clients.size() << " client(s))\n";
                }
            }

            serverMessages.push_back({message.connection, response.str()});
        }

        else if (message.text == "exit") {
            std::ostringstream response;

            auto lobbyMapIt = clientLobbyMap.find(message.connection);
            if (lobbyMapIt != clientLobbyMap.end()) {
                auto lobbyIt = lobbies.find(lobbyMapIt->second);

                if (lobbyIt != lobbies.end()) {
                    lobbyIt->second.removeClient(message.connection);
                    clientLobbyMap.erase(message.connection);

                    response << "Exited lobby " << lobbyMapIt->second << ".\n";
                } else {
                    std::cerr << "FATAL ERROR: Client-lobby mapping is out of sync!\n"
                              << "Client " << message.connection.id
                              << " is mapped to non-existent lobby id " << lobbyMapIt->second
                              << "\n";
                    std::abort();
                }

            } else {
                response << "You are not in a lobby.\n";
            }
            serverMessages.push_back({message.connection, response.str()});
        }

        else if (message.text.rfind("create ", 0) == 0) {
            std::string lobbyName = message.text.substr(7);

            std::ostringstream response;

            if (clientLobbyMap.find(message.connection) != clientLobbyMap.end()) {
                response << "You are already in a lobby. Use 'exit' to leave it first.\n";
            } else {
                size_t newId = nextLobbyId++;
                lobbies[newId] = networking::Lobby(newId, lobbyName);
                lobbies[newId].addClient(message.connection);
                clientLobbyMap[message.connection] = newId;

                response << "Created and joined lobby [" << newId << "] " << lobbyName << ".\n";
            }

            serverMessages.push_back({message.connection, response.str()});
        }

        else if (message.text.rfind("join ", 0) == 0) {
            std::string idStr = message.text.substr(5);

            std::ostringstream response;

            if (clientLobbyMap.find(message.connection) != clientLobbyMap.end()) {
                response << "You are already in a lobby. Use 'exit' to leave it first.\n";
            } else {
                try {
                    size_t lobbyId = std::stoull(idStr);
                    auto it = lobbies.find(lobbyId);
                    if (it != lobbies.end()) {
                        it->second.addClient(message.connection);
                        clientLobbyMap[message.connection] = lobbyId;
                        response << "Joined lobby [" << lobbyId << "] " << it->second.getName()
                                 << "\n";
                    } else {
                        response << "Lobby with ID " << lobbyId << " does not exist.\n";
                    }
                } catch (const std::exception&) {
                    response << "Invalid lobby ID format.\n";
                }
            }

            serverMessages.push_back({message.connection, response.str()});
        }

        else {
            auto lobbyIt = clientLobbyMap.find(message.connection);
            if (lobbyIt != clientLobbyMap.end()) {
                size_t lobbyId = lobbyIt->second;
                auto lobbyMapIt = lobbies.find(lobbyId);
                if (lobbyMapIt != lobbies.end()) {
                    assert(lobbyMapIt->second.clients.size() != 0);

                    std::ostringstream msgStream;
                    msgStream << message.connection.id << " > " << message.text;
                    lobbyMapIt->second.appendMessage(msgStream.str());
                }
            } else {
                std::ostringstream response;
                response << "You are not in a lobby. Join or create one first.\n";
                serverMessages.push_back({message.connection, response.str()});
            }
        }
    }
    return MessageResult{serverMessages, quit};
}

// This function is for the lobbies
std::deque<Message> buildOutgoing() {
    std::deque<Message> outgoing;

    for (auto& [lobbyId, lobby] : lobbies) {
        const auto& log = lobby.log;
        if (log.empty())
            continue;

        for (const auto& client : lobby.clients) {
            outgoing.push_back({client, log});
        }

        lobby.clearLog();
    }

    return outgoing;
}

std::string getHTTPMessage(const char* htmlLocation) {
    if (access(htmlLocation, R_OK) != -1) {
        std::ifstream infile{htmlLocation};
        return std::string{std::istreambuf_iterator<char>(infile),
                           std::istreambuf_iterator<char>()};
    }

    std::cerr << "Unable to open HTML index file:\n" << htmlLocation << "\n";
    std::exit(-1);
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage:\n  " << argv[0] << " <port> <html response>\n"
                  << "  e.g. " << argv[0] << " 4002 ./webchat.html\n";
        return 1;
    }

    const unsigned short port = std::stoi(argv[1]);
    Server server{port, getHTTPMessage(argv[2]), onConnect, onDisconnect};

    while (true) {
        bool errorWhileUpdating = false;
        try {
            server.update();
        } catch (std::exception& e) {
            std::cerr << "Exception from Server update:\n"
                      << " " << e.what() << "\n\n";
            errorWhileUpdating = true;
        }

        const auto incoming = server.receive();
        const auto [serverMessages, shouldQuit] = processMessages(server, incoming);
        const auto outgoing = buildOutgoing();
        server.send(outgoing);
        server.send(serverMessages);

        if (shouldQuit || errorWhileUpdating) {
            break;
        }

        sleep(1);
    }

    return 0;
}
