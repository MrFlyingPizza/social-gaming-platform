#include "Expression.h"

namespace sg {
    std::string actionKeywordToString(int keyword){
        switch(keyword){
            case 0: return "upfrom";
            case 1: return "size";
            case 2: return "contain";
            case 3: return "collect";
            case 4: return "elements";
        }
        return "Unknown!";
    };

    std::string identKeywordToString(int keyword){
        switch(keyword){
            case 0: return "players";
            case 1: return "audience";
            case 2: return "elements";
            case 3: return "configuration";
        }
        return "Unknown!";
    };

    std::string operatorToString(int op) {
        switch (op) {
            case 0: return "+";
            case 1: return "-";
            case 2: return "*";
            case 3: return "/";
            case 4: return "!";
            case 5: return ".";
            case 6: return "||";
            case 7: return "=";
            case 8: return "&&";
            default: 
                throw std::runtime_error("Unknown Operator enum value");
        }
    }

    std::optional<ActionKeyword> stringToActionKeyword(const std::string& s) {
        static const std::unordered_map<std::string, ActionKeyword> table {
            {"upfrom", ActionKeyword::upfrom},
            {"size", ActionKeyword::size},
            {"contains", ActionKeyword::contains},
            {"collect", ActionKeyword::collect}
        };

        auto it = table.find(s);
        if (it != table.end()) return it->second;
        return std::nullopt;
    }

    std::optional<IdentifierKeyword> stringToIdentKeyword(const std::string& s) {
        static const std::unordered_map<std::string, IdentifierKeyword> table {
            {"players", IdentifierKeyword::players},
            {"audience", IdentifierKeyword::audience},
            {"elements", IdentifierKeyword::elements},
            {"configuration", IdentifierKeyword::configuration}
        };

        auto it = table.find(s);
        if (it != table.end()) return it->second;
        return std::nullopt;
    }

    std::optional<Operator> stringToOperator(std::string opType){
        static const std::unordered_map<std::string, Operator> table {
            {"+", Operator::Add},
            {"-", Operator::Sub},
            {"*", Operator::Mul},
            {"/", Operator::Div},
            {"!", Operator::Negate},
            {".", Operator::Dot},
            {"||", Operator::OR},
            {"=", Operator::Equal},
            {"&&", Operator::AND}
        };
        auto it = table.find(opType);
        if (it != table.end()) return it->second;
        return std::nullopt;
    };

    void printExpr(std::vector<Expression> exprList) {
        for (const auto& expr : exprList) {  // iterate over all expressions
            std::visit([](auto&& node) {
                using T = std::decay_t<decltype(node)>;
                if constexpr (std::is_same_v<T, sg::ActionKeyword>) {
                    std::cout << "ActionKeyword: " << sg::actionKeywordToString(static_cast<int>(node)) << "\n";
                } 
                else if constexpr (std::is_same_v<T, sg::IdentifierKeyword>) {
                    std::cout << "IdentifierKeyword: " << sg::identKeywordToString(static_cast<int>(node)) << "\n";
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
                else if constexpr (std::is_same_v<T, sg::Operator>) {
                    std::cout << "Operator: " << sg::operatorToString(static_cast<int>(node)) << "\n";
                }
            }, expr.node); // visit the node inside each expression
        }
    }

    bool stob(std::string s){
        if (s == "true"){
            return true;
        }
        else if (s == "false"){
            return false;
        }
        else{
            throw std::runtime_error("Unknown string to boolean conversion: " + s);
        }
    };
}