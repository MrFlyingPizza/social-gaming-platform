#include "Game.h"

#include <cpp-tree-sitter.h>
#include "Rules.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "Parse.h"
#include "Spec.h"
#include "TranslateRules.h"

static std::string slurp(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

namespace game {
// Game calls on parseSpec to do all the parsing and initializes the host. In the future I think we
// will need to pass the queue to parsespec so it can communicate with game to do things like add
// variables to each player or audience member, end game, etc.
Game::Game(const size_t& ID, const sg::Value& name) : hostName(name.asString()), gameID(ID) {
    sg::Map playerMap;
    assert(name.isString());
    player::Player host(name, std::move(playerMap));
    players.insert({name.asString(), host});
    const std::string src = slurp("../games/rock-paper-scissors.game");
    sg::Parser(src, gameSpec).parse();
}
// player joins
void Game::addPlayer(const sg::Value& playerName) {
    sg::Map playerMap;
    assert(playerName.isString());
    player::Player newPlayer = player::Player(playerName, std::move(playerMap));
    players.insert({playerName.asString(), newPlayer});
}
// player leaves
void Game::removePlayer(const std::string& name) {
    size_t removed = players.erase(name);
    assert(removed != 0);
}
// TODO - Will be called when all statements have been ran OR host leaves
void Game::endGame() {
    // somehow notify server to close the lobby
}

void Game::startGame(){
    //assign per player variables
    for(auto& [playerName, player]: players){
        for(auto& [key, val]: gameSpec.perPlayer){
            player.addPlayerValue(key,val);
        }
    }
    //load rules
    for (auto &rule : gameSpec.rules){
        rule::AllRules currentRule = rule::TranslateRules(rule);
        rules.push(std::move(currentRule));
    }
}

void Game::step(){
    //run game
    if (!rules.empty()){
        rule::AllRules currentRule = std::move(rules.top());
        std::visit([this](auto& rulePtr) { rulePtr.run(*this);}, currentRule);
        rules.pop();
    }
    else{
        endGame();
    }
}

void Game::addRules(std::vector<rule::AllRules>& newRules){
    for (auto& rule: newRules){
        rules.push(std::move(rule));
    }
}
}  // namespace game