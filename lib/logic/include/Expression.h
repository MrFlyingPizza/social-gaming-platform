#pragma once
#include <memory>
#include <variant>
#include <iostream>
#include <unordered_map>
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
    struct Expression;

    struct BinaryOperator {
        Operator op;
        std::unique_ptr<Expression> lhs;
        std::unique_ptr<Expression> rhs;
    };

    struct UnaryOperator {
        Operator op;
        std::unique_ptr<Expression> subexpr;
    };

    using ExprVariant = std::variant<ActionKeyword, IdentifierKeyword, VariableName, bool, int, BinaryOperator, UnaryOperator>;

    struct Expression {
        ExprVariant node;
    };

    //helpers for implementation later in evaluator or in parseRules
    std::string actionKeywordToString(int keyword);
    std::string identKeywordToString(int keyword);
    void printExpr(const Expression& expr);
};
