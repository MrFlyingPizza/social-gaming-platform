// Logic v2 scope

#include "Game/Scope.h"

#include <cpp-tree-sitter.h>

#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#include "Game/Game.h"
#include "Interpreter/Interpreter.h"
#include "Parser/Parse.h"
#include "Parser/Spec.h"
#include "Parser/Value.h"

namespace scope {

Scope::Scope(game::Game& game, interpreter::Interpreter& interp)
    : gameRef(game), interpreter(interp) {}

Scope::Scope(game::Game& game, Scope* parent, interpreter::Interpreter& parentInterp)
    : gameRef(game), parentScope(parent), interpreter(parentInterp) {
    if (parent) {
        // shallow copy of pointers using shared_ptr
        scopeVariables = parent->scopeVariables;
    }
}

void Scope::step() {
    // If already finished, nothing to do
    if (isFinished())
        return;

    // Go over the children first, stepping all the way in
    // Essentially a depth-first traversal
    bool allChildrenFinished = true;
    for (auto& child : childScopes) {
        child.second->step();
        if (!child.second->isFinished()) {
            allChildrenFinished = false;
        }
    }

    if (!allChildrenFinished)
        return;

    // Should have some return type to indicate if finished or not
    // Better to be an enum but for now a bool will do

    // bool outOfRules = interpreter.runSingleRule();

    // if(!outOfRules) return;

    // No children + no rules so done
    finished = true;
}

void Scope::addNestedScope(const std::string& scopeName) {
    auto child = std::make_unique<Scope>(gameRef, this, interpreter);
    childScopes.emplace(scopeName, std::move(child));
}

void Scope::removeNestedScope(const std::string& scopeName) {
    // Super minimal implementation
    childScopes.erase(scopeName);
}

void Scope::addVariable(const std::string& name, const parser::Value& value) {
    scopeVariables[name] = std::make_shared<parser::Value>(value);
}

const parser::Value Scope::getVariable(const std::string& name) const {
    return *scopeVariables.at(name);
}

void Scope::updateVariable(const std::string& name, const parser::Value& value) {
    if (scopeVariables.find(name) != scopeVariables.end()) {
        *(scopeVariables[name]) = value;
    } else if (parentScope) {
        parentScope->updateVariable(name, value);
    } else {
        // Can throw... but won't for now
        // throw std::runtime_error("Variable " + name + " not found in any scope.");
    }
}

Scope* Scope::getNestedScope(const std::string& name) const {
    auto it = childScopes.find(name);
    if (it != childScopes.end())
        return it->second.get();
    return nullptr;
}

}  // namespace scope
