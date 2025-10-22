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
    ForRule::ForRule(std::string& variableName, std::string& listName, std::vector<std::unique_ptr<Rule<ForRule>>> rules){
        freshVariable = std::move(variableName);
        statementList = std::move(rules);
        list = std::move(listName);
    };
    std::optional<std::vector<rule::AllRules>> ForRule::operator()() {
        std::vector<rule::AllRules> result;
        result.reserve(statementList.size());

        for (auto& stmt : statementList) {
            result.emplace_back(std::move(stmt)); // wrap into variant
        }
        statementList.clear();
    };
    ParallelForRule::ParallelForRule(std::string& variableName, std::string& listName, std::vector<std::unique_ptr<Rule<ForRule>>> rules){
        freshVariable = std::move(variableName);
        statementList = std::move(rules);
        list = std::move(listName);
    };
    std::optional<std::vector<rule::AllRules>> ParallelForRule::operator()() {
        return std::nullopt;
    };
    WhileRule::WhileRule(std::string& expression, std::string& listName, std::vector<std::unique_ptr<Rule<ForRule>>> rules){
        expr = std::move(expression);
        statementList = std::move(rules);
        list = std::move(listName);
    };
    std::optional<std::vector<rule::AllRules>> WhileRule::operator()() {
        return std::nullopt;
    };
}