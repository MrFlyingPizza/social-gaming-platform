#pragma once
#include <string>
#include <vector>
#include <span>
#include <variant>
#include "Value.h"
#include <optional>
#include "Rule.h"
#include "Game.h"

namespace rule {
    struct ForRule{
        ForRule(std::string& variableName, std::string& listName, std::vector<Rule<ForRule>> rules);
        void operator ()();

        std::string freshVariable;
        std::string list;
        std::vector<Rule<ForRule>> statementList;
    };
    struct ParallelForRule{
        ParallelForRule(std::string& variableName, std::string& listName, std::vector<Rule<ForRule>> rules);
        void operator ()();

        std::string freshVariable;
        std::string list;
        std::vector<Rule<ForRule>> statementList;
    };
    struct WhileRule{
        WhileRule(std::string& expression, std::string& listName, std::vector<Rule<ForRule>> rules);
        void operator ()();

        std::string expr;
        std::string list;
        std::vector<Rule<ForRule>> statementList;
    };
    struct AllRules : std::variant<
    Rule<ForRule>,
    Rule<ParallelForRule>,
    Rule<WhileRule>
    > {using variant::variant; };
}