#include "Parser/ExpressionParser.h"

namespace parser {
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
            case 9: return "<-";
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
            {"&&", Operator::AND},
            {"<-", Operator::Assign},
            {"stores to", Operator::Assign}
        };
        auto it = table.find(opType);
        if (it != table.end()) return it->second;
        return std::nullopt;
    };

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