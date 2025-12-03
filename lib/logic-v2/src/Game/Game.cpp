#include "Game/Game.h"

#include <algorithm>
#include <cassert>
#include <iostream>

#include "Game/Scope.h"
#include "Parser/Parse.h"
namespace game {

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

    // Initialize interpreter environment from the top-level spec fields.
    initializeEnvironmentFromSpec();

    // Add the host as the first player, with full player bookkeeping.
    addPlayer(hostName_);
}

Game::~Game() = default;  // instantiated where Scope is complete

void Game::initializeEnvironmentFromSpec() {
    auto& env = interp_.env();

    // Global variables: initial values from the spec.
    env.variables = spec_.variables;  // copy

    // Global constants: read-only values from the spec.
    env.constants = spec_.constants;  // copy

    // Audience is dynamic. We do NOT populate env.audience here.
    // Instead, per-audience acts as a template in spec_.perAudience.
}

bool Game::audienceEnabled() const noexcept {
    // Audience is allowed only if:
    //  - configuration { audience: true }
    //  - and a per-audience template exists.
    return spec_.config.audience && !spec_.perAudience.empty();
}

int64_t Game::addAudienceMember() {
    assert(audienceEnabled() && "Attempted to add audience member when audience is disabled");

    parser::Map state = spec_.perAudience;  // copy template
    interp_.env().audience.push_back(std::move(state));

    return static_cast<int64_t>(interp_.env().audience.size() - 1);
}

void Game::removeAudienceMember(std::size_t index) {
    auto& audience = interp_.env().audience;
    assert(index < audience.size() && "removeAudienceMember: index out of range");

    audience.erase(audience.begin() + static_cast<std::ptrdiff_t>(index));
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

    interp_.env().players.push_back(interpreter::Player{playerId, name, std::move(perPlayerState)});

    return playerId;
}

void Game::removePlayer(const std::string& name) {
    auto& players = interp_.env().players;

    auto it = std::find_if(players.begin(), players.end(),
                           [&](const interpreter::Player& p) { return p.name == name; });

    // For now, treat removing a non-existent player as a logic error.
    assert(it != players.end() && "Attempted to remove non-existent player by name");

    const bool removingHost = (it->id == hostId_);
    players.erase(it);

    if (removingHost) {  // If the host leaves, end the game.
        running_ = false;
    }
}

void Game::removePlayer(const int64_t id) {
    auto& players = interp_.env().players;

    auto it = std::find_if(players.begin(), players.end(),
                           [&](const interpreter::Player& p) { return p.id == id; });

    assert(it != players.end() && "Attempted to remove non-existent player by id");

    const bool removingHost = (id == hostId_);
    players.erase(it);

    if (removingHost) {
        running_ = false;
    }
}

void Game::initializeGlobalScope() {
    globalScope =
        std::make_unique<scope::Scope>(*this, interp_);  // Parent is nullptr automatically

    // Add players and per player data to global scope
    const auto& players = getPlayerMap();
    globalScope->addVariable("players", parser::Value{players});

    // Add config variable map to global scope
    const auto& spec = getConfigMap();
    globalScope->addVariable("config", parser::Value{spec});

    // Add copy for variables and constants
    globalScope->addVariable("variables", parser::Value(spec_.variables));
    globalScope->addVariable("constants", parser::Value(spec_.constants));
    // Need per audience??
}

void Game::startGame() {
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

    // Collect outbound from interpreter
    std::queue<interpreter::OutboundEvent> newEvents = interp_.takeOutbound();
    while (!newEvents.empty()) {
        outbound_.push(std::move(newEvents.front()));
        newEvents.pop();
    }

    running_ = false;
}

interpreter::OutboundEvent Game::popOutbound() {
    assert(hasOutbound() && "popOutbound called on empty queue");
    interpreter::OutboundEvent ev = std::move(outbound_.front());
    outbound_.pop();
    return ev;
}

parser::Map Game::getPlayerMap() const {
    return spec_.perPlayer;
};
parser::Map Game::getConfigMap() const {
    return spec_.config.setup;
};

}  // namespace game
