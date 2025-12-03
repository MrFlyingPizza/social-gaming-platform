#pragma once
#include <iostream>
#include <memory> 
#include <unordered_map>
#include <optional>
#include <vector>
#include <variant>
#include "Utils/AttributeKeys.h"
/*
    Used to help parse expression strings into expression objects
*/
namespace parser {
    enum class Operator {Add, Sub, Mul, Div, Negate, Dot, OR, Equal, AND, Assign};
    enum class ActionKeyword {upfrom, size, contains, collect};
    enum class IdentifierKeyword {players, audience, elements, configuration};
    struct VariableName {std::string name;};

    using Kind = std::variant<ActionKeyword, IdentifierKeyword, Operator, VariableName, bool, int>;
    struct Expression {
        Kind node;
        
        Expression(Kind k) : node(std::move(k)) {}
    };
    //helpers for implementation later in evaluator or in parseRules
    std::string actionKeywordToString(ActionKeyword keyword);
    std::string identKeywordToString(IdentifierKeyword keyword);
    std::string operatorToString(Operator op);
    std::optional<ActionKeyword> stringToActionKeyword(const std::string& s);
    std::optional<Operator> stringToOperator(std::string opType);
    std::optional<IdentifierKeyword> stringToIdentKeyword(const std::string& s);
    bool stob(std::string s);
};
