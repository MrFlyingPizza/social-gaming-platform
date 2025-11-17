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
Scope::Scope(game::Game& game, Scope* parent = nullptr)
    : gameRef(game), parentScope(parent) {}

void Scope::initializeGlobalScopeRules() {
    auto& spec = gameRef.getSpec();
    for (auto& rule : spec.rules) {
        rule::AllRules currentRule = rule::TranslateRules(rule);
        rules.pushBack(std::move(currentRule));
    }
}

void Scope::step() {
     // If already finished, nothing to do.
    if (isFinished()) return;

    // 1. First step all children (depth-first execution)
    bool allChildrenFinished = true;
    for (auto &child : childScopes) {
        child.second->step();
        if (!child.second->rules.empty()) {
            allChildrenFinished = false;
        }
    }

    // If children are not done, this scope cannot continue yet.
    if (!allChildrenFinished) return;

    // 2. Children finished → execute your own rules.
    if (!rules.empty()) {
        auto currentRule = rules.pop();

        std::visit(
            [this](auto &rulePtr) {
                using T = std::decay_t<decltype(rulePtr)>;

                if constexpr (std::is_same_v<T, std::monostate>) {
                    std::cerr << "Stepping over invalid rule!\n";
                } else {
                    // The rule gets access to *this* Scope, so it can spawn children.
                    rulePtr.run(gameRef, evaluator);
                }
            },
            currentRule
        );

        return;
    }

    // 3. No children + no rules → we are finished.
    finished = true;
}

void Scope::addNestedScope(const std::string& scopeName) {
    // super minimal implementation
    Scope newScope(gameRef, this);
    childScopes.emplace(scopeName, newScope);
}

void Scope::removeNestedScope(const std::string& scopeName) {
    // super minimal implementation
    childScopes.erase(scopeName);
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

void Scope::addVariable(std::string varName, sg::Value value) {
    scopeVariables.emplace(std::move(varName), std::move(value));
}

} // namespace scope_stack
