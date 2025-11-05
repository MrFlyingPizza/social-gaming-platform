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
        /*
        this part still needs to be refactored, but currently just showing roughly what the idea is. we'd be able to dynamically determine what the expression is
        */
        while(!result.empty()){
            auto current = result.front();
            result.pop();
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