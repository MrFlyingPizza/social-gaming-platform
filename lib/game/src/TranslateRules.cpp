#include "TranslateRules.h"

namespace rule{
    rule::AllRules TranslateRules(sg::Rule& ruleToBeConverted){
        std::unordered_map<std::string, std::queue<sg::Value>> context;
        if (ruleToBeConverted.kind == "for"){
            std::string varName = ruleToBeConverted.attrs.at("var").asString();
            std::string iterableName = ruleToBeConverted.attrs.at("iterable").asString();
            rule::Rule<rule::ForRule> translatedForRule {rule::ForRule(varName, iterableName, ruleToBeConverted.body, context)};
            return translatedForRule;
        }
        else if (ruleToBeConverted.kind == "scores"){
            std::vector<std::string> keys;
            for (auto& expr : ruleToBeConverted.exprs){
                if (expr.isList()){
                    for (auto& e : expr.asList()){
                        keys.push_back(e.asString());
                    }
                }
            }
            rule::Rule<rule::Scores> translatedScoresRule {rule::Scores(keys, context)};
            return translatedScoresRule;
        }
        else{
            return std::monostate{};
        }
    }
}