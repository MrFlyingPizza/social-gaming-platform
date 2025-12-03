//#include <cpp-tree-sitter.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "Game/Game.h"
#include "Parser/Parse.h"
#include "Parser/Spec.h"
#include "PrintHelper.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <game-spec-file>\n";
        return 1;
    }
    const std::string path = argv[1];

    // For now, host name is a simple string
    std::string hostName = "host-player";
    std::size_t gameID = 1;

    std::cout << "\n=== Game demo ===\n";

    // Construct game with the path to the .game file.
    game::Game game(gameID, path, hostName, std::cout);

    // Start the game: this loads the spec into the interpreter.
    game.startGame();

    // --- Access interpreter environment ---
    auto& interp = game.interpreter();
    auto& env = interp.env();

    // === Constants ===
    std::cout << "\n=== Env.constants ===\n";
    if (env.constants.empty()) {
        std::cout << "  <none>\n";
    } else {
        for (const auto& [key, val] : env.constants) {
            std::cout << "  ";
            print_helpers::printPairsPretty(key, val);
        }
    }

    // === Variables ===
    std::cout << "\n=== Env.variables ===\n";
    if (env.variables.empty()) {
        std::cout << "  <none>\n";
    } else {
        for (const auto& [key, val] : env.variables) {
            std::cout << "  ";
            print_helpers::printPairsPretty(key, val);
        }
    }

    // === Audience ===
    std::cout << "\n=== Audience support ===\n";
    std::cout << "  audienceEnabled(): "
              << (game.audienceEnabled() ? "true" : "false") << "\n";
              
    if (game.audienceEnabled()) {
        std::cout << "  Adding an audience member...\n";
        int64_t audienceIndex = game.addAudienceMember();
        std::cout << "  Added audience member at index " << audienceIndex << "\n";
    }

    std::cout << "\n=== Env.audience ===\n";
    if (env.audience.empty()) {
        std::cout << "  <no audience members>\n";
    } else {
        for (std::size_t i = 0; i < env.audience.size(); ++i) {
            std::cout << "  audience[" << i << "]:\n";
            for (const auto& [key, val] : env.audience[i]) {
                std::cout << "    ";
                print_helpers::printPairsPretty(key, val);
            }
        }
    }

    // === Players ===
    std::cout << "\n=== Players after Game construction ===\n";
    for (const auto& player : env.players) {
        std::cout << "Player id=" << player.id
                  << ", name=\"" << player.name << "\"\n";
        std::cout << "  perPlayer:\n";
        for (const auto& [key, val] : player.perPlayer) {
            std::cout << "    "; // indent for perPlayer entries
            print_helpers::printPairsPretty(key, val);
        }
        std::cout << "\n";
    }
    std::cout << "=== End players dump ===\n";

    std::cout << "\n=== End of game demo ===\n";
    return 0;
}


// Simple loop: with the current implementation, this will
// execute exactly once, because step() marks running_ = false
// after interpreter.run() finishes its program.
// while (game.running()) {
//     std::cout << "[GameDemo] Calling step()...\n";
//     game.step();
// }

// In the next iteration, once we wire outbound events from rules,
// we can dump them here, e.g.:
//
// while (game.hasOutbound()) {
//     game::OutboundEvent ev = game.popOutbound();
//     std::cout << "[Outbound] token=" << ev.token
//               << " target=" << ev.target
//               << " value=" << ev.value << "\n";
// }
