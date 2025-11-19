#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "Game/Game.h"
#include "Parse.h"
#include "Spec.h"

static std::string slurp(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <game-spec-file>\n";
        return 1;
    }

    const std::string path = argv[1];

    // For now, host name is a simple string sg::Value.
    sg::Value hostName = {"host-player"};
    std::size_t gameID = 1;

    std::cout << "=== Game demo (interpreter + visitor) ===\n";

    // Construct game with the path to the .game file.
    game::Game game(gameID, hostName, path, std::cout);

    // Start the game: this loads the spec into the interpreter.
    game.startGame();

    // Simple loop: with the current implementation, this will
    // execute exactly once, because step() marks running_ = false
    // after interpreter.run() finishes its program.
    while (game.running()) {
        std::cout << "[GameDemo] Calling step()...\n";
        game.step();
    }

    std::cout << "=== End of game demo ===\n";

    // In the next iteration, once we wire outbound events from rules,
    // we can dump them here, e.g.:
    //
    // while (game.hasOutbound()) {
    //     game::OutboundEvent ev = game.popOutbound();
    //     std::cout << "[Outbound] token=" << ev.token
    //               << " target=" << ev.target
    //               << " value=" << ev.value << "\n";
    // }

    return 0;
}
