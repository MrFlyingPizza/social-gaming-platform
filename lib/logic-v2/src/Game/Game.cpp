#include "Game/Game.h"
#include "Parser/Parse.h"

#include <algorithm>
#include <cassert>
#include <iostream>

namespace game {

void printValue(const parser::Value& v, int indent) {
    std::string pad(indent * 2, ' ');
    if (v.isNull()) {
        std::cout << pad << "null\n";
    } else if (v.isBool()) {
        // std::cout << pad << (v.asBool() ? "true" : "false") << "\n";
        std::cout << pad << v.asBool() << "\n";
    } else if (v.isInt()) {
        std::cout << pad << v.asInt() << "\n";
    } else if (v.isDouble()) {
        std::cout << pad << v.asDouble() << "\n";
    } else if (v.isString()) {
        std::cout << pad << "\"" << v.asString() << "\"\n";
    } else if (v.isPair()) {
        std::cout << pad << "\"" << v.asPair().first << " , " << v.asPair().second << "\"\n";
    } else if (v.isList()) {
        std::cout << pad << "[\n";
        for (const auto& item : v.asList()) {
            printValue(item, indent + 1);
        }
        std::cout << pad << "]\n";
    } else if (v.isMap()) {
        std::cout << pad << "{\n";
        for (const auto& [key, val] : v.asMap()) {
            std::cout << pad << "  " << key << ": ";
            if (val.isMap() || val.isList()) {
                std::cout << "\n";
                printValue(val, indent + 2);
            } else {
                printValue(val, 0);
            }
        }
        std::cout << pad << "}\n";
    }
}

void printPairsPretty(const std::string& key, const parser::Value& val) {
    std::cout << key << ": ";
    if (val.isMap() || val.isList()) {
        std::cout << "\n";
        printValue(val, 1);
    } else {
        printValue(val, 0);
    }
}


Game::Game(std::size_t id, const std::string& gameFile, const std::string& hostName,
           std::ostream& out)
    : gameID_(id),
      gameFile_(gameFile),
      hostName_(hostName),
      spec_{},
      // Interpreter is constructed after spec_ is default-constructed.
      // It will read the *same* spec_ instance that we parse into below.
      interp_(spec_, out),
      running_(false),
      outbound_{},
      inbound_{} {
    // Parse .game file into spec_.
    const std::string src = parser::slurp(gameFile_);
    parser::Parse(src, spec_).parse();

    std::cout << "==== perPlayer from Game ctor ====\n";
    for (const auto& [key, val] : spec_.perPlayer) {
        printPairsPretty(key, val); 
    }
    std::cout << "==== end perPlayer from Game ctor ====\n";

    // Add the host as the first player, with full player bookkeeping.
    // addPlayer(hostName);
}

int64_t Game::addPlayer(const std::string& name) {
    const int64_t playerId = nextPlayerID_++;

    // std::cout << "==== Player Info: ====\n";
    // std::cout << "PerPlayer size: " << spec_.perPlayer.size() << "\n";
    // std::cout << "==== Finish Player Info ====\n";

    parser::Map perPlayerState = spec_.perPlayer;  // 1 copy

    interp_.env().players.push_back(
        interpreter::Player{playerId, std::move(name), std::move(perPlayerState)}
    );
    return playerId;
}

void Game::removePlayer(const std::string& name) {
    auto& players = interp_.env().players;

    auto it = std::find_if(
        players.begin(), players.end(),
        [&](const interpreter::Player& p) { return p.name == name; }
    );

    // For now, treat removing a non-existent player as a logic error.
    assert(it != players.end() && "Attempted to remove non-existent player by name");

    const bool removingHost = (it->id == hostId_);
    players.erase(it);

    if (removingHost) { // If the host leaves, end the game.
        running_ = false;
    }
}

void Game::removePlayer(const int64_t id) {
    auto& players = interp_.env().players;

    auto it = std::find_if(
        players.begin(), players.end(),
        [&](const interpreter::Player& p) { return p.id == id; }
    );

    assert(it != players.end() && "Attempted to remove non-existent player by id");

    const bool removingHost = (id == hostId_);
    players.erase(it);

    if (removingHost) {
        running_ = false;
    }
}

void Game::initializeGlobalScope() {
    globalScope = std::make_unique<scope::Scope>(*this); // Parent is nullptr automatically

    // Add players and per player data to global scope
    const auto& players = getPlayerMap();
    globalScope->addVariable("players", sg::Value{players});

    // Add config variable map to global scope
    const auto& spec = getConfigMap();
    globalScope->addVariable("config", sg::Value{spec});

    // Add copy for variables and constants
    globalScope->addVariable("variables", sg::Value(gameSpec.variables));
    globalScope->addVariable("constants", sg::Value(gameSpec.constants));

    globalScope->initializeGlobalScopeRules();

    // Need per audience??
}

void Game::startGame() {
    // Build the interpreter program from the parsed spec.
    interp_.load();

    std::cout << "Game " << gameID_ << " has started!\n";
    running_ = true;
}

void Game::step() {
    if (!running_) {
        return;
    }

    // For now, this is "run to completion": interpreter processes all rules
    // currently in its program deque. Later we can switch to single-step
    // execution if desired.
    interp_.run();

    // Once we've run the whole rule program once, consider the game finished.
    running_ = false;
}

OutboundEvent Game::popOutbound() {
    assert(hasOutbound() && "popOutbound called on empty queue");
    OutboundEvent ev = std::move(outbound_.front());
    outbound_.pop();
    return ev;
}

sg::Map Game::getPlayerMap() const{
    return players;
};
sg::Map Game::getConfigMap() const{
    return gameSpec.config.setup;
};

}  // namespace game
