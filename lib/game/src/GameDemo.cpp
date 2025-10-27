#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "Parse.h"
#include "Game.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: bin/game_test <path-to-.game>\n";

        return 1;
    }
    const std::string path = argv[1];
    sg::Value name = {"testName"};
    size_t gameID = 1;
    game::Game test = game::Game(gameID, name, path);
    test.startGame();
    while(test.running){
        std::cout<< "calling step !!\n"; 
        test.step();
    }
}