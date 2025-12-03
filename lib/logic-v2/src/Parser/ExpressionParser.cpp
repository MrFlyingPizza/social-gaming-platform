#include "Parser/ExpressionParser.h"

namespace parser {
    std::string actionKeywordToString(ActionKeyword keyword){
        switch(keyword){
            case ActionKeyword::upfrom: return sg::attribute_keys::UpFrom;
            case ActionKeyword::size: return sg::attribute_keys::Size;
            case ActionKeyword::contains: return sg::attribute_keys::Contains;
            case ActionKeyword::collect: return sg::attribute_keys::Collect;
        }
        return "Unknown!";
    };

    std::string identKeywordToString(IdentifierKeyword keyword){
        switch(keyword){
            case IdentifierKeyword::players: return sg::attribute_keys::Players;
            case IdentifierKeyword::audience: return sg::attribute_keys::Audience;
            case IdentifierKeyword::elements: return sg::attribute_keys::Elements;
            case IdentifierKeyword::configuration: return sg::attribute_keys::Configuration;
        }
        return "Unknown!";
    };

    std::string operatorToString(Operator op) {
        switch (op) {
            case Operator::Add: return "+";
            case Operator::Sub: return "-";
            case Operator::Mul: return "*";
            case Operator::Div: return "/";
            case Operator::Negate: return "!";
            case Operator::Dot: return ".";
            case Operator::OR: return "||";
            case Operator::Equal: return "=";
            case Operator::AND: return "&&";
            case Operator::Assign: return "<-";
            default: 
                throw std::runtime_error("Unknown Operator enum value");
        }
    }

    std::optional<ActionKeyword> stringToActionKeyword(const std::string& s) {
        static const std::unordered_map<std::string, ActionKeyword> table {
            {sg::attribute_keys::UpFrom, ActionKeyword::upfrom},
            {sg::attribute_keys::Size, ActionKeyword::size},
            {sg::attribute_keys::Contains, ActionKeyword::contains},
            {sg::attribute_keys::Collect, ActionKeyword::collect}
        };

        auto it = table.find(s);
        if (it != table.end()) return it->second;
        return std::nullopt;
    }

    std::optional<IdentifierKeyword> stringToIdentKeyword(const std::string& s) {
        static const std::unordered_map<std::string, IdentifierKeyword> table {
            {sg::attribute_keys::Players, IdentifierKeyword::players},
            {sg::attribute_keys::Audience, IdentifierKeyword::audience},
            {sg::attribute_keys::Elements, IdentifierKeyword::elements},
            {sg::attribute_keys::Configuration, IdentifierKeyword::configuration}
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