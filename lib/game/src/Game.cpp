#include "Game.h"

#include <cpp-tree-sitter.h>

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
    listOfPlayers.insert({name.asString(), host});
    const std::string src = slurp("../games/rock-paper-scissors.game");
    sg::Parser(src, gameSpec).parse();
}
// player joins
void Game::addPlayer(const sg::Value& playerName) {
    sg::Map playerMap;
    assert(playerName.isString());
    player::Player newPlayer = player::Player(playerName, std::move(playerMap));
    listOfPlayers.insert({playerName.asString(), newPlayer});
}
// player leaves
void Game::removePlayer(const std::string& name) {
    size_t removed = listOfPlayers.erase(name);
    assert(removed != 0);
}
// TODO - Will be called when all statements have been ran OR host leaves
void Game::endGame() {
    // somehow notify server to close the lobby
}

void Game::startGame(){
    //assign per player variables
    for(auto& [playerName, player]: listOfPlayers){
        for(auto& [key, val]: gameSpec.perPlayer){
            player.addPlayerValue(key,val);
        }
    }
    //load rules
    for (auto &rule : gameSpec.rules){
        rule::AllRules currentRule = rule::TranslateRules(rule);
        rules.push(std::move(currentRule));
    }
    //run game
    while(!rules.empty()){
        rule::AllRules currentRule = std::move(rules.top());
        std::visit([this](auto& rulePtr) { 
            if (rulePtr) { // ensure unique_ptr is not null
                auto maybeNewRules = rulePtr->run();
                if (maybeNewRules) { // only if run() returned rules
                    for (auto& r : *maybeNewRules) {
                        rules.push(std::move(r)); // move each new rule onto the stack
                    }
                }
            }
        }, currentRule);
        rules.pop();
    }
}

}  // namespace game