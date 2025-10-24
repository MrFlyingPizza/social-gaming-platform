#include "TranslateRules.h"

namespace rule{
    rule::AllRules TranslateRules(sg::Rule& ruleToBeConverted){
        if (ruleToBeConverted.kind == "for"){
            std::string varName = ruleToBeConverted.attrs.at("var").asString();
            std::string iterableName = ruleToBeConverted.attrs.at("iterable").asString();
            rule::Rule<rule::ForRule> translatedForRule {rule::ForRule(varName, iterableName, ruleToBeConverted.body)};
            return translatedForRule;
        }
        else if (ruleToBeConverted.kind == "scores"){
            std::vector<std::string> testVector;
            for (auto& expr : ruleToBeConverted.exprs){
                if (expr.isList()){
                    for (auto& e : expr.asList()){
                        testVector.push_back(e.asString());
                    }
                }
            }
            rule::Rule<rule::Scores> translatedScoresRule {rule::Scores(testVector)};
            return translatedScoresRule;
        }
        else{
            return std::monostate{};
        }
    }
}