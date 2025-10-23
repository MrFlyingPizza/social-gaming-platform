#pragma once
#include <string>
#include <vector>
#include <span>
#include <variant>
#include "Value.h"
#include <optional>
#include "Rule.h"

namespace rule {
    struct ForRule{
        ForRule(std::string& variableName, std::string& listName, std::vector<rule::AllRules> rules);
        void operator ()(game::Game& gameState);

        std::string freshVariable;
        std::string list;
        std::vector<rule::AllRules> statementList;
    };
    struct ParallelForRule{
        ParallelForRule(std::string& variableName, std::string& listName, std::vector<Rule<AllRules>> rules);
        void operator ()(game::Game& gameState);

        std::string freshVariable;
        std::string list;
        std::vector<Rule<AllRules>> statementList;
    };
    struct WhileRule{
        WhileRule(std::string& expression, std::string& listName, std::vector<Rule<AllRules>> rules);
        void operator ()(game::Game& gameState);

        std::string expr;
        std::string list;
        std::vector<Rule<AllRules>> statementList;
    };
    struct AllRules : std::variant<
    Rule<ForRule>,
    Rule<ParallelForRule>,
    Rule<WhileRule>
    > {using variant::variant; };
}