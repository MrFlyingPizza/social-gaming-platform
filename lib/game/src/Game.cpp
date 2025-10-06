#include <cpp-tree-sitter.h>

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "Game.h"
#include "Parse.h"
#include "Spec.h"
#include "Value.h"

static std::string slurp(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}
namespace game {
    Game::Game(const sg::Value& ID, const sg::Value& name) : gameID(ID), hostName(name.asString()) {
        sg::Map playerMap;
        assert(name.isString());
        player::Player host(name, std::move(playerMap));
        listOfPlayers.insert({name.asString(), playerMap});
    }
    void Game::addPlayer(const sg::Value& playerName){
        sg::Map playerMap;
        assert(playerName.isString());
        player::Player p = player::Player(playerName, std::move(playerMap));
        listOfPlayers.insert({playerName.asString(), playerMap});
    }
    void Game::removePlayer(const std::string& name){
        size_t removed = listOfPlayers.erase(name);
        assert(removed != 0);
    }
}
int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: <Path to game.cpp> <path-to .game>\n";
        return 1;
    }

    const std::string src = slurp(argv[1]);
    sg::GameSpec spec = sg::parseSpec(src);

    return 0;
}
