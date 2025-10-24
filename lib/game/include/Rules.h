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
        ForRule(std::string variableName, std::string listName, std::vector<sg::Rule> rules);
        void operator ()(game::Game& gameState);

        std::string freshVariable;
        std::string list;
        std::vector<sg::Rule> statementList;
    };
    struct ParallelForRule{
        ParallelForRule(std::string variableName, std::string listName, std::vector<sg::Rule> rules);
        void operator ()(game::Game& gameState);

        std::string freshVariable;
        std::string list;
        std::vector<sg::Rule> statementList;
    };
    struct WhileRule{
        WhileRule(std::string expression, std::string listName, std::vector<sg::Rule> rules);
        void operator ()(game::Game& gameState);

        std::string expr;
        std::string list;
        std::vector<sg::Rule> statementList;
    };
    struct Scores{
        Scores(std::vector<std::string> keys);
        void operator ()(game::Game& gameState);

        std::vector<std::string> keys;
    };
    struct AllRules : std::variant<
    std::monostate,
    Rule<ForRule>,
    Rule<ParallelForRule>,
    Rule<WhileRule>,
    Rule<Scores>
    > {using variant::variant; };
}