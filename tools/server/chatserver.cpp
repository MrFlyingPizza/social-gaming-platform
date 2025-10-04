/////////////////////////////////////////////////////////////////////////////
//                         Single Threaded Networking
//
// This file is distributed under the MIT License. See the LICENSE file
// for details.
/////////////////////////////////////////////////////////////////////////////


#include "Server.h"
#include "Lobby.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unistd.h>
#include <vector>
#include <unordered_map>
#include <cassert>


using networking::Server;
using networking::Connection;
using networking::Message;


std::vector<Connection> clients;
std::unordered_map<std::string, networking::Lobby> lobbies;
std::unordered_map<Connection, std::string, networking::ConnectionHash> clientLobbyMap;

void
onConnect(Connection c) {
  std::cout << "New connection found: " << c.id << "\n";
  clients.push_back(c);
}


void
onDisconnect(Connection c) {
    std::cout << "Connection lost: " << c.id << "\n";
    auto eraseBegin = std::remove(clients.begin(), clients.end(), c);
    clients.erase(eraseBegin, clients.end());

    auto it = clientLobbyMap.find(c);
    if (it != clientLobbyMap.end()) {
        std::string lobbyId = it->second;
        if (lobbies.find(lobbyId) != lobbies.end()) {
            lobbies[lobbyId].removeClient(c);
        }
        clientLobbyMap.erase(it);
    }
}


struct MessageResult {
  std::string result;
  bool shouldShutdown;
};


MessageResult
processMessages(Server& server, const std::deque<Message>& incoming) {
  std::ostringstream result;
  bool quit = false;
  for (const auto& message : incoming) {
    if (message.text == "quit") {
      server.disconnect(message.connection);

    } else if (message.text == "shutdown") {
      std::cout << "Shutting down.\n";
      quit = true;

    } else if (message.text.rfind("create ", 0) == 0) {
      std::string lobbyId = message.text.substr(7);

      if (lobbies.find(lobbyId) == lobbies.end()) {
          lobbies[lobbyId] = networking::Lobby(lobbyId);
      }
      lobbies[lobbyId].addClient(message.connection);
      clientLobbyMap[message.connection] = lobbyId;
      result << "Created and joined lobby " << lobbyId << "\n";
    } 

    else if (message.text.rfind("join ", 0) == 0) {
      std::string lobbyId = message.text.substr(5);

      auto it = lobbies.find(lobbyId);
      if (it != lobbies.end()) {
          it->second.addClient(message.connection);
          clientLobbyMap[message.connection] = lobbyId;
          result << "Joined lobby " << lobbyId << "\n";
      } else {
          result << "Lobby " << lobbyId << " does not exist.\n";
      }
    }

    else {
      auto lobbyIt = clientLobbyMap.find(message.connection);
      if (lobbyIt != clientLobbyMap.end()) {
        std::string lobbyId = lobbyIt->second;
        auto lobbyMapIt = lobbies.find(lobbyId);
        if (lobbyMapIt != lobbies.end()) {
          assert(lobbyMapIt->second.clients.size() != 0);
          
          std::ostringstream msgStream;
          msgStream << message.connection.id << " > " << message.text;
          lobbyMapIt->second.appendMessage(msgStream.str());
        }
      } else {
        result << "You are not in a lobby. Join or create one first.\n";
      }
    }
  }
  return MessageResult{result.str(), quit};
}

std::deque<Message>
buildOutgoing(const std::string& serverLog) {
  std::deque<Message> outgoing;
  if (!clients.empty() && !serverLog.empty()) {
    outgoing.push_back({clients[0], serverLog});
  }
  return outgoing;
}

std::deque<Message>
buildOutgoing() {
  std::deque<Message> outgoing;

  // Create a copy of lobby IDs to avoid iterator invalidation
  std::vector<std::string> lobbyIds;
  for (const auto& [lobbyId, lobby] : lobbies) {
    lobbyIds.push_back(lobbyId);
  }

  for (const auto& lobbyId : lobbyIds) {
    auto lobbyIt = lobbies.find(lobbyId);
    if (lobbyIt == lobbies.end()) {
      continue;
    }
    
    auto& lobby = lobbyIt->second;
    const auto& log = lobby.log;
    if (log.empty()) continue;

    for (const auto& client : lobby.clients) {
        outgoing.push_back({client, log});
    }

    // Clear the lobby log after sending
    lobby.clearLog();
  }

  return outgoing;
}


std::string
getHTTPMessage(const char* htmlLocation) {
  if (access(htmlLocation, R_OK ) != -1) {
    std::ifstream infile{htmlLocation};
    return std::string{std::istreambuf_iterator<char>(infile),
                       std::istreambuf_iterator<char>()};

  }

  std::cerr << "Unable to open HTML index file:\n"
            << htmlLocation << "\n";
  std::exit(-1);
}


int
main(int argc, char* argv[]) {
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
    const auto [log, shouldQuit] = processMessages(server, incoming);
    const auto outgoing = buildOutgoing();
    server.send(outgoing);

    // server log for debugging
    const auto server_outgoing = buildOutgoing(log);
    server.send(server_outgoing);

    if (shouldQuit || errorWhileUpdating) {
      break;
    }

    sleep(1);
  }

  return 0;
}

