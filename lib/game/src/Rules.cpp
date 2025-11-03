#include "Rules.h"
#include <ranges>
#include <algorithm>
#include <memory>
#include <execution>
#include "Game.h"
#include <iostream>
namespace rule {
    //TODO:Add newly created variable name to list of known game variables / constants / etc.
    ForRule::ForRule(std::string variableName, std::string listName, std::vector<sg::Rule> rules, std::unordered_map<std::string, std::queue<sg::Value>> context){
        freshVariable = variableName;
        statementList = rules;
        list = listName;
        this->context = context;
    };
    /*
        Still needs to be implemented properly
    */
    void ForRule::operator()(game::Game& gameState, rule::Evaluator evaluator) {
        //determine expression
        std::queue<sg::Value> result = evaluator.evaluateListExpression(list, gameState);
        //give as context for other rules to use that may be inside it so they know where we are
        context.insert({freshVariable,result});
        //just for proof of concept, will be changed later once TranslateRules is more completed
        int maxRounds = 2;
        gameState.addRules(statementList, context);
        if (list == "configuration.rounds.upfrom(1)"){
            for (int i = 1; i < maxRounds; i++){
                gameState.addRules(statementList, context);
            }
        }
    };
    ParallelForRule::ParallelForRule(std::string variableName, std::string listName, std::vector<sg::Rule> rules, std::unordered_map<std::string, std::queue<sg::Value>> context){
        freshVariable = variableName;
        statementList = rules;
        list = listName;
        this->context = context;
    };
    void ParallelForRule::operator()(game::Game& gameState, rule::Evaluator evaluator) {
        //perform parallelForRule
    };
    WhileRule::WhileRule(std::string expression, std::string listName, std::vector<sg::Rule> rules, std::unordered_map<std::string, std::queue<sg::Value>> context){
        expr = expression;
        statementList = rules;
        list = listName;
        this->context = context;
    };
    void WhileRule::operator()(game::Game& gameState, rule::Evaluator evaluator) {
       //perform whileRule
    };
    //will need to change once we figure out how we want to store recipient name
    Scores::Scores(std::vector<std::string> keys, std::unordered_map<std::string, std::queue<sg::Value>> context) : keys(keys), context(context){}
    void Scores::operator()(game::Game& gameState, rule::Evaluator evaluator) {
        //queues message based on keys and displays to all players
        for (auto& key : keys){
            gameState.addMessage(key);
        }
    };
}