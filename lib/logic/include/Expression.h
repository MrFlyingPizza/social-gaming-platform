#pragma once
#include <memory>
#include <variant>
#include <iostream>
#include <unordered_map>
#include <optional>
#include <vector>
/*
    Operators define operations as well as continue the tree. ActionKeyword, KnownMap, VariableName define values themselves and will always be on the lhs.
    The rhs will usually contain a BinaryOperator unless the rhs is the leaf of the expression in which case it will be a value 
    (ActionKeyword, KnownMap, VariableName, bool, int). UnaryOperator is a special case for when we want to negate an expression such as 
    '!players.elements.weapon.contains(weapon.name)'.
*/
namespace sg {
    enum class Operator {Add, Sub, Mul, Div, Negate, Dot, OR, Equal, AND};
    enum class ActionKeyword {upfrom, size, contains, collect};
    enum class IdentifierKeyword {players, audience, elements, configuration};
    struct VariableName {std::string name;};

    using Kind = std::variant<ActionKeyword, IdentifierKeyword, Operator, VariableName, bool, int>;
    struct Expression {
        Kind node;
        
        Expression(Kind k) : node(std::move(k)) {}
    };
    //helpers for implementation later in evaluator or in parseRules
    std::string actionKeywordToString(int keyword);
    std::string identKeywordToString(int keyword);
    std::string operatorToString(Operator op);
    std::optional<ActionKeyword> stringToActionKeyword(const std::string& s);
    std::optional<Operator> stringToOperator(std::string opType);
    std::optional<IdentifierKeyword> stringToIdentKeyword(const std::string& s);
    bool stob(std::string s);
    void printExpr(std::vector<Expression> exprList);
};
