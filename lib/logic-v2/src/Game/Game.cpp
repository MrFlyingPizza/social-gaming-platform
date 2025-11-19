#include "Game/Game.h"

#include <cassert>
#include <fstream>
#include <sstream>

#include "Parse.h"

namespace game {

// Local helper: read whole file to string.
std::string Game::slurp(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

Game::Game(std::size_t id,
           const sg::Value& hostName,
           const std::string& gameFile,
           std::ostream& out)
    : gameID_(id),
      hostName_{},
      gameFile_(gameFile),
      players_{},
      spec_{},
      // Interpreter is constructed after spec_ is default-constructed.
      // It will read the *same* spec_ instance that we parse into below.
      interp_(spec_, out),
      running_{false},
      outbound_{} {

    // Host name must be a string for now.
    assert(hostName.isString());
    hostName_ = hostName.asString();

    // Initialize players_ map with host entry.
    sg::Map hostState;  // Empty per-player state for now.
    players_.insert({hostName_, sg::Value(std::move(hostState))});

    // Parse .game file into spec_.
    const std::string src = slurp(gameFile_);
    sg::Parser(src, spec_).parse();
}

// player joins
void Game::addPlayer(const sg::Value& playerName) {
    assert(playerName.isString());

    sg::Map playerState;  // per-player state starts empty
    players_.insert({playerName.asString(), sg::Value(std::move(playerState))});
}

// player leaves
void Game::removePlayer(const std::string& name) {
    std::size_t removed = players_.erase(name);
    assert(removed != 0 && "Attempted to remove non-existent player");

    // If the host leaves, end the game.
    if (name == hostName_) {
        running_ = false;
    }
}

void Game::startGame() {
    // rule execution is entirely delegated to the interpreter.
    // For now, we simply build the interpreter program.
    //
    // Later, when we wire Environment to spec (constants/variables/per-player),
    // this will also be where we seed interpreter::Environment.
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
    assert(!outbound_.empty() && "popOutbound called on empty queue");
    OutboundEvent ev = std::move(outbound_.front());
    outbound_.pop();
    return ev;
}

}  // namespace game
