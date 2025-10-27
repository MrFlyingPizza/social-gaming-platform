#include "Rules.h"
#include <ranges>
#include <algorithm>
#include <memory>
#include <execution>
#include "Game.h"
#include <iostream>

namespace rule {
    //TODO:Add newly created variable name to list of known game variables / constants / etc.
    ForRule::ForRule(std::string variableName, std::string listName, std::vector<sg::Rule> rules){
        freshVariable = variableName;
        statementList = rules;
        list = listName;
    };
    /*
        Still needs to be implemented properly
    */
    void ForRule::operator()(game::Game& gameState) {
        // std::cout << "for rule operator called" << std::endl;
        //just for proof of concept, will be changed later once TranslateRules is more completed
        int maxRounds = 1;
        if (list == "configuration.rounds.upfrom(1)"){
            for (int i = 0; i < maxRounds; i++){
                gameState.addRules(statementList);
            }
        }
        else{
            gameState.addRules(statementList);
        }
    };
    ParallelForRule::ParallelForRule(std::string variableName, std::string listName, std::vector<sg::Rule> rules){
        freshVariable = std::move(variableName);
        statementList = std::move(rules);
        list = std::move(listName);
    };
    void ParallelForRule::operator()(game::Game& gameState) {
        //perform parallellForRule
    };
    WhileRule::WhileRule(std::string expression, std::string listName, std::vector<sg::Rule> rules){
        expr = std::move(expression);
        statementList = std::move(rules);
        list = std::move(listName);
    };
    void WhileRule::operator()(game::Game& gameState) {
       //perform whileRule
    };
    //will need to change once we figure out how we want to store recipient name
    Scores::Scores(std::vector<std::string> keys) : keys(std::move(keys)){}
    void Scores::operator()(game::Game& gameState) {
        // std::cout << "scores operator called" << std::endl;
        //queues message based on keys and displays to all players
        for (auto& key : keys){
            gameState.addMessage(key);
        }
    };
}