// Logic v2 scope

#include "logic-v2/include/Game/Scope.h"
#include "logic-v2/include/Game/Game.h"
#include <cpp-tree-sitter.h>
#include "Rules.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "logic-v2/include/Parser/Parse.h"
#include "logic-v2/include/Parser/Spec.h"
#include "TranslateRules.h"


namespace scope {

Scope::Scope(game::Game& game, std::vector<sg::Rule>& newRules) : gameRef(game){
    addRules(newRules);
}

Scope::Scope(game::Game& game, std::vector<sg::Rule>& newRules, Scope* parent)
    : gameRef(game), parentScope(parent) {

    if (parent) {
        // shallow copy of pointers using shared_ptr
        scopeVariables = parent->scopeVariables;
    }

    addRules(newRules);
}

void Scope::initializeGlobalScopeRules() {
    auto& spec = gameRef.spec();
    for (auto& rule : spec.rules) {
        rule::AllRules currentRule = rule::TranslateRules(rule);
        rules.pushBack(std::move(currentRule));
    }
}

void Scope::step() {
     // If already finished, nothing to do
    if (isFinished()) return;

    // Go over the children first, stepping all the way in
    // Essentially a depth-first traversal
    bool allChildrenFinished = true;
    for (auto &child : childScopes) {
        child.second->step();
        if (!child.second->isFinished()) {
            allChildrenFinished = false;
        }
    }

    if (!allChildrenFinished) return;

    // If Children are finished, then execute your own rules
    // Took this part from the Game.cpp implementation
    if (!rules.empty()) {
        auto currentRule = rules.pop();

        std::visit(
            [this](auto &rulePtr) {
                using T = std::decay_t<decltype(rulePtr)>;

                if constexpr (std::is_same_v<T, std::monostate>) {
                    std::cerr << "Stepping over invalid rule!\n";
                } else {
                    // The rule gets access to *this* Scope, so it can create new children
                    rulePtr.run(gameRef, evaluator);
                }
            },
            currentRule
        );

        return;
    }

    // No children + no rules so done
    finished = true;
}

void Scope::addNestedScope(const std::string& scopeName) {
    auto child = std::make_unique<Scope>(gameRef, this);
    childScopes.emplace(scopeName, std::move(child));
}

void Scope::removeNestedScope(const std::string& scopeName) {
    // Super minimal implementation
    childScopes.erase(scopeName);
}

void Scope::addRules(std::vector<sg::Rule>& newRules) {
    std::vector<rule::AllRules> translatedRules;
    translatedRules.reserve(newRules.size());
    for (auto& rule: newRules){
        rule::AllRules currentRule = rule::TranslateRules(rule);
        if (std::holds_alternative<std::monostate>(currentRule)) {
            std::cout << "Kind: "<< rule.kind << "\n Raw: " 
            << rule.raw<<"\nRule not added since translation for it does not exist! \n";
        }
        else{
            translatedRules.push_back(currentRule);
        }
    }
    rules.pushList(translatedRules);
}

void Scope::addVariable(const std::string& name, const sg::Value& value) {
    scopeVariables[name] = std::make_shared<sg::Value>(value);
}

const sg::Value Scope::getVariable(const std::string& name) const {
    return *scopeVariables.at(name);
}

void Scope::updateVariable(const std::string& name, const sg::Value& value) {
    if (scopeVariables.find(name) != scopeVariables.end()) {
        *(scopeVariables[name]) = value;
    } else if (parentScope) {
        parentScope->updateVariable(name, value);
    } else {
        // Can throw... but won't for now
        //throw std::runtime_error("Variable " + name + " not found in any scope.");
    }
}

} // namespace scope
