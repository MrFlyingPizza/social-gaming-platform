#pragma once

#include <cstddef>
#include <queue>
#include <string>
#include <unordered_map>
#include <ostream>

#include "Spec.h"
#include "Value.h"
#include "Interpreter/Interpreter.h"

namespace game {

/**
 * OutboundEvent
 * - token  : what kind of event this is (e.g. "message", "score", etc.)
 * - target : "all", a specific player id, or other addressing scheme
 * - value  : payload to be delivered (e.g. message text, JSON blob, etc.)
 *
 * For now the interpreter still prints directly, but we will route
 * certain rule types (e.g. message, scores, input) into this queue later.
 */
struct OutboundEvent {
    std::string token;
    std::string target;
    std::string value;
};

/**
 * Game
 *
 * Thin orchestration layer around:
 *  - the parsed GameSpec
 *  - the visitor-based Interpreter
 *  - player bookkeeping
 *  - an outbound queue for messages towards the outside world.
 *
 * delegates rule execution entirely to the interpreter.
 */
class Game {
public:
    /**
     * Construct a game instance.
     *
     * @param id        Logical game/lobby id (for the server; currently informational).
     * @param hostName  Name of the host player (sg::Value must be a string).
     * @param gameFile  Path to the `.game` spec file.
     * @param out       Stream used by the interpreter for debug/log output.
     *
     * The constructor:
     *  - stores basic metadata
     *  - creates a players map with the host
     *  - parses the `.game` file into `spec_`
     *  - constructs the interpreter bound to that spec.
     */
    Game(std::size_t id,
         const sg::Value& hostName,
         const std::string& gameFile,
         std::ostream& out = std::cout);

    /// Add a new player to the game by name (sg::Value is expected to hold a string).
    void addPlayer(const sg::Value& playerName);

    /// Remove a player by their name; if the host leaves, the game ends.
    void removePlayer(const std::string& name);

    /// Start the game: prepare the interpreter program and mark `running_ = true`.
    void startGame();

    /// Advance the game by running all rules once (for now this is "run to completion").
    void step();

    /// Whether the game is still considered running.
    bool running() const noexcept { return running_; }

    /// Access to the parsed spec (read/write).
    sg::GameSpec& spec() noexcept { return spec_; }
    const sg::GameSpec& spec() const noexcept { return spec_; }

    /// Access to the underlying interpreter.
    interpreter::Interpreter& interpreter() noexcept { return interp_; }
    const interpreter::Interpreter& interpreter() const noexcept { return interp_; }

    // --- Outbound queue API -------------------------------------------------

    /**
     * Enqueue an outbound event.
     *
     * For now this is only used by the game/demo. Later, rule structs
     * (e.g. MessageRule) will call into this via callbacks on Context.
     */
    void enqueueOutbound(OutboundEvent ev) { outbound_.push(std::move(ev)); }

    /// Check whether there is anything waiting to be delivered.
    bool hasOutbound() const noexcept { return !outbound_.empty(); }

    /**
     * Pop the next outbound event from the queue.
     * Caller should check `hasOutbound()` first.
     */
    OutboundEvent popOutbound();

private:
    // Utility: read the entire file into a string.
    static std::string slurp(const std::string& path);

    //* Basic game metadata
    std::size_t gameID_{0};
    std::string hostName_;
    std::string gameFile_;

    // NOTE: This is intentionally simple for now: key = player name
    // value = sg::Value holding that player's per-player map.
    // Later we can align this with interpreter::Player / Environment.
    sg::Map players_;

    // Parsed game spec (configuration, constants, variables, rules, etc.)
    sg::GameSpec spec_;

    // Visitor-based interpreter over `spec_.rules`.
    interpreter::Interpreter interp_;

    // Is the game currently running?
    bool running_{false};

    // Outbound queue with structured events (token / target / value).
    std::queue<OutboundEvent> outbound_;
    // Inbound queue with raw string events (e.g. player commands)
    std::queue<std::string> inbound; // TODO: this is unused right now
};

}  // namespace game
