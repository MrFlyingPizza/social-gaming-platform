#include "Scope.h"
#include <cpp-tree-sitter.h>
#include "Rules.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "Parse.h"
#include "Game.h"
#include "Spec.h"
#include "TranslateRules.h"


namespace scope {

// Just starting with setting the game reference only
// Maybe we want to pass in other things?
Scope::Scope(game::Game& game)
    : gameRef(game) {}

void Scope::initializeGlobalScope() {
    for (auto it = gameRef.getSpec().rules.begin(); it != gameRef.getSpec().rules.end(); ++it) {
        rule::AllRules currentRule = rule::TranslateRules(*it);
        rules.pushBack(std::move(currentRule));
    }
}

void Scope::step() {
    // implementation
    if (!rules.empty()){
        rule::AllRules currentRule = rules.pop();
        std::visit([this](auto& rulePtr) { 
            using T = std::decay_t<decltype(rulePtr)>;
            if constexpr (std::is_same_v<T, std::monostate>) {
                std::cerr << "Stepping over invalid rule!\n";
            } else {
                rulePtr.run(gameRef); // Not sure if this is correct in context
            }
        }, currentRule);
    }
    else{
        //endGame();
        // Would rather step out of scope here instead
        // Will be implemented later
        return;
    }
}

void Scope::addNestedScope(const std::string& scopeName) {
    // super minimal implementation
    Scope newScope(gameRef);
    nestedScopes.emplace(scopeName, newScope);
}

void Scope::removeNestedScope(const std::string& scopeName) {
    // super minimal implementation
    nestedScopes.erase(scopeName);
}

void Scope::addRules(std::vector<sg::Rule>& newRules) {
    std::vector<rule::AllRules> translatedRules;
    translatedRules.reserve(newRules.size());
    for (auto& rule: newRules){
        rule::AllRules currentRule = rule::TranslateRules(rule);
        if (std::holds_alternative<std::monostate>(currentRule)) {
            std::cout << "Kind: "<< rule.kind << "\n Raw: " << rule.raw<<"\nRule not added since translation for it does not exist! \n";
        }
        else{
            translatedRules.push_back(currentRule);
        }
    }
    rules.pushList(translatedRules);
}

} // namespace scope_stack
