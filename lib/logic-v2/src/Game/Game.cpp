#include "Game/Game.h"
#include "Parser/Parse.h"

#include <algorithm>
#include <cassert>
#include <iostream>

namespace game {

Game::Game(std::size_t id,
           const std::string& gameFile,
           const std::string& hostName,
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

    // Initialize interpreter environment from the top-level spec fields:
    // 1. per-audience (template stays in spec_.perAudience for now)
    // 2. variables     -> env.variables
    // 3. constants     -> env.constants
    initializeEnvironmentFromSpec();

    // Add the host as the first player
    addPlayer(hostName_);
}

void Game::initializeEnvironmentFromSpec() {
    auto& env = interp_.env();

    // 1. per-audience: spec_.perAudience holds the default map for each
    //    audience member. We keep env.audience empty until/if we add
    //    audience members dynamically using this template.
    //    (Nothing to copy here yet, but this establishes the ordering.)

    // 2. variables: initial global variables from the spec.
    env.variables = spec_.variables;   // copy

    // 3. constants: read-only global constants from the spec.
    env.constants = spec_.constants;   // copy
}

int64_t Game::addPlayer(const std::string& name) {
    const int64_t playerId = nextPlayerID_++;

    // Start from the per-player defaults defined in the spec.
    parser::Map perPlayerState = spec_.perPlayer;  // copy defaults

    // Prevent .game spec from overriding identity fields, then set them.
    perPlayerState.erase("id");
    perPlayerState.erase("name");
    perPlayerState["id"] = parser::Value(playerId);
    perPlayerState["name"] = parser::Value(name);

    interp_.env().players.push_back(
        interpreter::Player{playerId, name, std::move(perPlayerState)}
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

}  // namespace game
