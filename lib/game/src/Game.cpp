#include <cpp-tree-sitter.h>

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "Game.h"
#include "Parse.h"
#include "Spec.h"
#include "Value.h"

namespace game {
    Game::Game(const size_t& ID, const sg::Value& name) : gameID(ID), hostName(name.asString()) {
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