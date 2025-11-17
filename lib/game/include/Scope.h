#pragma once
#include "Value.h"
#include <cstdint>
#include <cassert>
#include <cstdint>
#include <queue>
#include <stack>
#include "Rules.h"
#include "Spec.h"
#include "RuleStack.h"

namespace scope
{

    class Scope
    {
        public:
            Scope(game::Game& game, Scope* parent);
            void Scope::initializeGlobalScopeRules();
            void step();                                // execute the next rule in the current scope
            void addNestedScope(const std::string& scopeName);
            void removeNestedScope(const std::string& scopeName);
            void addRules(std::vector<sg::Rule>& newRules);
            void addVariable(std::string varName, sg::Value value);
            bool isFinished() const { return finished; }
        private:
            game::Game& gameRef;                                            // reference to the main game object    
            rule::RuleStack rules;                                          // stack of rules to be executed
            std::unordered_map<std::string, std::unique_ptr<Scope>> childScopes;
            rule::Evaluator evaluator;
            std::unordered_map<std::string, sg::Value> scopeVariables;      // variables specific to this scope
            Scope* parentScope = nullptr;                                   // pointer to the parent scope (nullptr for global scope)
            bool finished = false;                                          // indicates if this scope has finished executing all its rules
    };
}
