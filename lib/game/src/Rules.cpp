#pragma once
#include "Rules.h"
#include <ranges>
#include <algorithm>
#include <memory>
#include <execution>
#include "Game.h"

namespace rule {
    /*
    TODO:
    Add newly created variable name to list of known game variables / constants / etc.
    Return rules
    */
    ForRule::ForRule(std::string& variableName, std::string& listName, std::vector<rule::AllRules> rules){
        freshVariable = std::move(variableName);
        statementList = std::move(rules);
        list = std::move(listName);
    };
    void ForRule::operator()(game::Game& gameState) {
        gameState.addRules(statementList); // wrap into variant
        statementList.clear();
    };
    ParallelForRule::ParallelForRule(std::string& variableName, std::string& listName, std::vector<Rule<AllRules>> rules){
        freshVariable = std::move(variableName);
        statementList = std::move(rules);
        list = std::move(listName);
    };
    void ParallelForRule::operator()(game::Game& gameState) {
        //perform parallellForRule
    };
    WhileRule::WhileRule(std::string& expression, std::string& listName, std::vector<Rule<AllRules>> rules){
        expr = std::move(expression);
        statementList = std::move(rules);
        list = std::move(listName);
    };
    void WhileRule::operator()(game::Game& gameState) {
       //perform whilerRule
    };
}