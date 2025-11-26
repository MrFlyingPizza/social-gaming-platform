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
Game::Game(const size_t& ID, const sg::Value& name, const std::string gameFile)
     : hostName(name.asString()), gameID(ID), gameFile(gameFile), globalScope() {
    sg::Map playerMap;
    assert(name.isString());
    //store host name so game can immediately ended if they leave
    hostName = name.asString();
    players.insert({name.asString(), sg::Value(std::move(playerMap))});
    const std::string src = slurp(gameFile);
    sg::Parser(src, gameSpec).parse();
}
// player joins
void Game::addPlayer(const sg::Value& playerName) {
    sg::Map playerMap;
    assert(playerName.isString());
    players.insert({playerName.asString(), sg::Value(std::move(playerMap))});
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

void Game::initializeGlobalScope() {
    globalScope = std::make_unique<scope::Scope>(*this); // Parent is nullptr automatically

    // Add players and per player data to global scope
    const auto& players = getPlayerMap();
    globalScope->addVariable("players", sg::Value{players});

    // Add config variable map to global scope
    const auto& spec = getConfigMap();
    globalScope->addVariable("config", sg::Value{spec});

    // Add copy for variables and constants flattened map
    globalScope->addVariable("variables", sg::Value(gameSpec.variables));
    globalScope->addVariable("constants", sg::Value(gameSpec.constants));

    globalScope->initializeGlobalScopeRules();

    // Need per audience??
}

void Game::startGame(){
    //assign per player variables
    for(auto& [playerName, player]: players){
        for(auto& [key, val]: gameSpec.perPlayer){
            player.asMap().insert({key,val});
        }
    }

    initializeGlobalScope();

    // Moved initialization of ruleStack within global scope to Scope class
    for (auto it = gameSpec.rules.begin(); it != gameSpec.rules.end(); ++it) {
        rule::AllRules currentRule = rule::TranslateRules(*it);
        rules.pushBack(std::move(currentRule));
    }
    std::cout<< "Game "<< gameID << " has started!\n";
    running = true;
}


// Also moved this into Scope class since it now holds rulesStack
void Game::step(){
    //run game
    if (!rules.empty()){
        rule::AllRules currentRule = rules.pop();
        std::visit([this](auto& rulePtr) { 
            using T = std::decay_t<decltype(rulePtr)>;
            if constexpr (std::is_same_v<T, std::monostate>) {
                std::cerr << "Stepping over invalid rule!\n";
            } else {
                rulePtr.run(*this, this->evaluator);
            }
        }, currentRule);
    }
    else{
        endGame();
        return;
    }
}


// I moved this part into Scope class since it now holds the global scope
// I will leave it here for now since we might want to discuss how to best structure this
// and so we don't break anything yet.
void Game::addRules(std::vector<sg::Rule>& newRules, std::unordered_map<std::string, std::queue<sg::Value>> context){
    std::vector<rule::AllRules> translatedRules;
    translatedRules.reserve(newRules.size());
    for (auto& rule: newRules){
        rule::AllRules currentRule = rule::TranslateRules(rule);
        if (std::holds_alternative<std::monostate>(currentRule)) {
            std::cout << "Kind: "<< rule.kind << "\n Raw: " << rule.raw<<"\nRule not added since translation for it does not exist! \n";
        }
        else{
            translatedRules.push_back(currentRule);
        }
    }
    rules.pushList(translatedRules);
}
//simple function for now, functionality will need to change. recipient will need to be specified or all.
void Game::addMessage(std::string msg){
    outbound.push(msg);
}

sg::GameSpec& Game::getSpec() { return gameSpec; }

sg::Map Game::getPlayerMap() const{
    return players;
};
sg::Map Game::getConfigMap() const{
    return gameSpec.config.setup;
};

sg::Map Game::getFlattenedMap() const{
    sg::Map flattenedMap;
    flattenedMap.insert({"variables", sg::Value(gameSpec.variables)});
    flattenedMap.insert({"constants", sg::Value(gameSpec.constants)});
    return flattenedMap;
};
}  // namespace game