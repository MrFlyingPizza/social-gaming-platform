#pragma once
#include <string>
#include <vector>
#include <span>
#include <variant>
#include "Value.h"
#include <optional>
#include "Rule.h"
#include "Spec.h"

namespace rule {
    struct ForRule{
        ForRule(std::string variableName, std::string listName, std::vector<sg::Rule> rules, std::unordered_map<std::string, std::queue<sg::Value>> context);
        void operator ()(game::Game& gameState, rule::Evaluator evaluator);

        std::string freshVariable;
        std::string list;
        std::vector<sg::Rule> statementList;
        std::unordered_map<std::string, std::queue<sg::Value>> context;
    };
    struct ParallelForRule{
        ParallelForRule(std::string variableName, std::string listName, std::vector<sg::Rule> rules, std::unordered_map<std::string, std::queue<sg::Value>> context);
        void operator ()(game::Game& gameState, rule::Evaluator evaluator);

        std::string freshVariable;
        std::string list;
        std::vector<sg::Rule> statementList;
        std::unordered_map<std::string, std::queue<sg::Value>> context;
    };
    struct WhileRule{
        WhileRule(std::string expression, std::string listName, std::vector<sg::Rule> rules, std::unordered_map<std::string, std::queue<sg::Value>> context);
        void operator ()(game::Game& gameState, rule::Evaluator evaluator);

        std::string expr;
        std::string list;
        std::vector<sg::Rule> statementList;
        std::unordered_map<std::string, std::queue<sg::Value>> context;
    };
    struct Scores{
        Scores(std::vector<std::string> keys, std::unordered_map<std::string, std::queue<sg::Value>> context);
        void operator ()(game::Game& gameState, rule::Evaluator evaluator);

        std::vector<std::string> keys;
        std::unordered_map<std::string, std::queue<sg::Value>> context;
    };
    struct AllRules : std::variant<
    std::monostate,
    Rule<ForRule>,
    Rule<ParallelForRule>,
    Rule<WhileRule>,
    Rule<Scores>
    > {using variant::variant; };
}