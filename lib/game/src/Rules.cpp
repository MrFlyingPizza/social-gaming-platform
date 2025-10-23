#pragma once
#include "Rules.h"
#include <ranges>
#include <algorithm>
#include <memory>
#include <execution>

namespace rule {
    /*
    TODO:
    Add newly created variable name to list of known game variables / constants / etc.
    Return rules
    */
    ForRule::ForRule(std::string& variableName, std::string& listName, std::vector<Rule<ForRule>> rules){
        freshVariable = std::move(variableName);
        statementList = std::move(rules);
        list = std::move(listName);
    };
    void ForRule::operator()() {
        std::vector<rule::AllRules> result;
        result.reserve(statementList.size());

        for (auto& stmt : statementList) {
            result.emplace_back(std::move(stmt)); // wrap into variant
        }
        statementList.clear();
    };
    ParallelForRule::ParallelForRule(std::string& variableName, std::string& listName, std::vector<Rule<ForRule>> rules){
        freshVariable = std::move(variableName);
        statementList = std::move(rules);
        list = std::move(listName);
    };
    void ParallelForRule::operator()() {
        //perform parallellForRule
    };
    WhileRule::WhileRule(std::string& expression, std::string& listName, std::vector<Rule<ForRule>> rules){
        expr = std::move(expression);
        statementList = std::move(rules);
        list = std::move(listName);
    };
    void WhileRule::operator()() {
       //perform whilerRule
    };
}