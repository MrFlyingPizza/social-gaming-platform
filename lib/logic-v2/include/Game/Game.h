#pragma once

#include <cstddef>
#include <queue>
#include <string>
#include <unordered_map>
#include <ostream>

#include "Parser/Spec.h"
#include "Parser/Value.h"
#include "Interpreter/Interpreter.h"
#include <memory>

namespace scope {
    class Scope;
}
namespace game {

/**
 * OutboundEvent
 * - token  : what kind of event this is (e.g. "message", "score", etc.)
 * - target : a specific player id
 * - value  : payload to be delivered (e.g. message text, JSON blob, etc.)
 *
 * For now the interpreter still prints directly, but we will route
 * certain rule types (e.g. message, scores, input) into this queue later.
 */
struct OutboundEvent {
    std::string token;
    int64_t target;
    std::string value;
};

// Scope forward declaration


/**
 * Game
 *
 * Thin orchestration layer around:
 *  - the parsed GameSpec
 *  - the visitor-based Interpreter
 *  - player bookkeeping
 *  - an outbound queue for messages towards the outside world.
 *
 * Delegates rule execution entirely to the interpreter.
 */
class Game {
public:
    /**
     * Construct a game instance.
     *
     * @param id        Logical game/lobby id (for the server; currently informational).
     * @param gameFile  Path to the `.game` spec file.
     * @param hostName  Name of the host player
     * @param out       Stream used by the interpreter for debug/log output.
     *
     * The constructor:
     *  - stores basic metadata
     *  - parses the `.game` file into `spec_`
     *  - initializes the interpreter environment from the spec
     *  - creates the host player with per-player defaults.
     */
    Game(std::size_t id,
         const std::string& gameFile,
         const std::string& hostName,
         std::ostream& out = std::cout);

    // Add a new player to the game by name.
    int64_t addPlayer(const std::string& playerName);
    // Remove a player by their name/id; if the host leaves, the game ends.
    void removePlayer(const std::string& name);
    void removePlayer(const int64_t id);

    // Audience helpers: dynamic list that can grow/shrink at runtime.
    // Returns true if the game spec supports an audience:
    // - configuration { audience: true }
    // - and a per-audience template exists.
    bool audienceEnabled() const noexcept;

    // Add a new audience member using spec_.perAudience as a template.
    // Returns the index of the new audience member.
    // Asserts audienceEnabled() is true.
    int64_t addAudienceMember();

    // Remove an audience member by index (no bounds checking).
    void removeAudienceMember(std::size_t index);

    // Start the game: prepare the interpreter program and mark `running_ = true`.
    void startGame();
    void initializeGlobalScope();

    // Advance the game by running all rules once (for now this is "run to completion").
    void step();

    // Whether the game is still considered running.
    bool running() const noexcept { return running_; }

    // Access to the parsed spec (read/write).
    parser::GameSpec& spec() noexcept { return spec_; }
    const parser::GameSpec& spec() const noexcept { return spec_; }

    parser::Map getPlayerMap() const;
    parser::Map getConfigMap() const;

    // Access to the underlying interpreter.
    interpreter::Interpreter& interpreter() noexcept { return interp_; }
    const interpreter::Interpreter& interpreter() const noexcept { return interp_; }

    //* --- Outbound queue API -------------------------------------------------
    // Enqueue a new outbound event
    void enqueueOutbound(OutboundEvent ev) { outbound_.push(std::move(ev)); }

    // Check whether there is anything waiting to be delivered.
    bool hasOutbound() const noexcept { return !outbound_.empty(); }

    OutboundEvent popOutbound();

private:
    // Initialize interpreter::Environment from top-level spec fields:
    //  - variables      -> env.variables
    //  - constants      -> env.constants
    // (per-audience stays only as a template in spec_.perAudience)
    void initializeEnvironmentFromSpec();

    // Basic game metadata
    std::size_t gameID_;
    std::string gameFile_;
    std::string hostName_;

    // Parsed game spec (configuration, constants, variables, rules, etc.)
    parser::GameSpec spec_;

    // Visitor-based interpreter over `spec_.rules`.
    interpreter::Interpreter interp_;

    // Is the game currently running?
    bool running_{false};

    // Outbound queue with structured events (token / target / value).
    std::queue<OutboundEvent> outbound_;
    // Inbound queue with raw string events (e.g. player commands)
    std::queue<std::string> inbound_; // TODO: this is unused right now

    const int64_t hostId_{0};
    // Player ID bookkeeping, next id to assign to a player (host gets id=0)
    int64_t nextPlayerID_{hostId_};

    std::unique_ptr<scope::Scope> globalScope;
};

}  // namespace game
