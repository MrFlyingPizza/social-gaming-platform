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
        ForRule(std::string& variableName, std::string& listName, std::vector<std::unique_ptr<Rule<ForRule>>> rules);
        std::optional<std::vector<rule::AllRules>> operator ()();

        std::string freshVariable;
        std::string list;
        std::vector<std::unique_ptr<Rule<ForRule>>> statementList;
    };
    struct ParallelForRule{
        ParallelForRule(std::string& variableName, std::string& listName, std::vector<std::unique_ptr<Rule<ForRule>>> rules);
        std::optional<std::vector<rule::AllRules>> operator ()();

        std::string freshVariable;
        std::string list;
        std::vector<std::unique_ptr<Rule<ForRule>>> statementList;
    };
    struct WhileRule{
        WhileRule(std::string& expression, std::string& listName, std::vector<std::unique_ptr<Rule<ForRule>>> rules);
        std::optional<std::vector<rule::AllRules>> operator ()();

        std::string expr;
        std::string list;
        std::vector<std::unique_ptr<Rule<ForRule>>> statementList;
    };
}