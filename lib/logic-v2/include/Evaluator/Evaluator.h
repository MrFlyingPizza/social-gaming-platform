#pragma once
#include <queue>
#include <vector>

#include "ExpressionParser.h"
#include "Internal.h"
#include "Spec.h"
#include "Value.h"
namespace evaluator {
using Ident = parser::IdentifierKeyword;
using Action = parser::ActionKeyword;
using Op = parser::Operator;
using Var = parser::VariableName;
struct Node {
    parser::Value val;
    std::unique_ptr<Node> left = nullptr;
    std::unique_ptr<Node> right = nullptr;

    Node() = default;
    Node(const parser::Value& v) : val(v) {}
};
struct Evaluator {
    void addVariableToNode(Node& node, const Var& expr, const interpreter::Environment& env);
    void addIdentToNode(Node& node, const Ident& var, const interpreter::Environment& env);
    std::unique_ptr<Node> createListTreeExpression(std::vector<parser::Expression> exprList,
                                                   interpreter::Environment env);
    bool evaluateBooleanExpression(std::vector<parser::Expression> exprList,
                                   interpreter::Environment env);
    std::vector<parser::Value> evaluateListExpression(std::vector<parser::Expression> exprList,
                                                      interpreter::Environment env);
    int evaluateIntegerExpression(std::vector<parser::Expression> exprList,
                                  interpreter::Environment env);
};
}  // namespace evaluator