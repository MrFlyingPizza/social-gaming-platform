#include "Expression.h"

std::string sg::actionKeywordToString(int keyword){
    switch(keyword){
        case 0: return "upfrom";
        case 1: return "size";
        case 2: return "contain";
        case 3: return "collect";
        case 4: return "elements";
    }
    return "Unknown!";
};

std::string sg::identKeywordToString(int keyword){
    switch(keyword){
        case 0: return "players";
        case 1: return "audience";
        case 2: return "elements";
        case 3: return "configuration";
    }
    return "Unknown!";
};

void sg::printExpr(const sg::Expression& expr) {
    std::visit([](auto&& node) {
        using T = std::decay_t<decltype(node)>;

        if constexpr (std::is_same_v<T, sg::ActionKeyword>) {
            std::cout << "ActionKeyword: " << actionKeywordToString(static_cast<int>(node)) << "\n";
        } 
        else if constexpr (std::is_same_v<T, sg::IdentifierKeyword>) {
            std::cout << "KnownMap: "<< identKeywordToString(static_cast<int>(node)) << "\n";
        }
        else if constexpr (std::is_same_v<T, sg::VariableName>) {
            std::cout << "Variable: " << node.name << "\n";
        }
        else if constexpr (std::is_same_v<T, bool>) {
            std::cout << "Bool literal: " << node << "\n";
        }
        else if constexpr (std::is_same_v<T, int>) {
            std::cout << "Int literal: " << node << "\n";
        }
        else if constexpr (std::is_same_v<T, sg::BinaryOperator>) {
            std::cout << "BinaryOperator\n";
            printExpr(*node.lhs);
            printExpr(*node.rhs);
        }
        else if constexpr (std::is_same_v<T, sg::UnaryOperator>) {
            std::cout << "UnaryOperator\n";
            printExpr(*node.subexpr);
        }
    }, expr.node);
}