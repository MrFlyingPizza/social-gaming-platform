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
Game::Game(const size_t& ID, const sg::Value& name, const std::string gameFile) : hostName(name.asString()), gameID(ID), gameFile(gameFile){
    sg::Map playerMap;
    assert(name.isString());
    player::Player host(name, std::move(playerMap));
    players.insert({name.asString(), host});
    const std::string src = slurp(gameFile);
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
    //host has left, game must close
    if (name == hostName){
        endGame();
    }
}
// TODO - Will be called when all statements have been ran OR host leaves
void Game::endGame() {
    // somehow notify server to close the lobby
    running = false;
    std::cout<< "Game has been notified to end!" <<std::endl;
}

void Game::startGame(){
    //assign per player variables
    for(auto& [playerName, player]: players){
        for(auto& [key, val]: gameSpec.perPlayer){
            player.addPlayerValue(key,val);
        }
    }
    //we load the first set of rules from reverse because we only want to print the score at the end
    for (auto it = gameSpec.rules.begin(); it != gameSpec.rules.end(); ++it) {
        rule::AllRules currentRule = rule::TranslateRules(*it);
        //only want to deal with one top level rule at a time
        if (it == gameSpec.rules.begin()){
            rules.push(std::move(currentRule));
        }
        else{
            otherTopLevelRules.push(std::move(currentRule));
        }
    }
    std::cout<< "Game "<< gameID << " has started!\n";
    running = true;
}

void Game::step(){
    //run game
    rule::AllRules currentRule;
    if (!rules.empty()){
        currentRule = rules.top();
        rules.pop();
    }
    else if (!deferredRules.empty()){
        currentRule = deferredRules.top();
        rules.push(currentRule);
        deferredRules.pop();
        currentRule = rules.top();
        rules.pop();
    }
    else if (!otherTopLevelRules.empty()){
        currentRule = otherTopLevelRules.top();
        rules.push(currentRule);
        otherTopLevelRules.pop();
        currentRule = rules.top();
        rules.pop();
    }
    else{
        endGame();
        return;
    }
    std::visit([this](auto& rulePtr) { 
        using T = std::decay_t<decltype(rulePtr)>;
        if constexpr (std::is_same_v<T, std::monostate>) {
            std::cerr << "Stepping over invalid rule!\n";
        } else {
            rulePtr.run(*this);
        }
    }, currentRule);
}

void Game::addRules(std::vector<sg::Rule>& newRules, bool delayed){
    for (auto& rule: newRules){
        rule::AllRules currentRule = rule::TranslateRules(rule);
        if (std::holds_alternative<std::monostate>(currentRule)) {
            std::cout << "Kind: "<< rule.kind << "\n Raw: " << rule.raw<<"\nRule not added since translation for it does not exist! \n";
        }
        else if (delayed){
            deferredRules.push(std::move(currentRule));
        }
        else{
            rules.push(std::move(currentRule));
        }
    }
}
//simple function for now, functionality will need to change. recipient will need to be specified or all.
void Game::addMessage(std::string msg){
    outbound.push(msg);
}
}  // namespace game