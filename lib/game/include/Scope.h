#pragma once
#include "Value.h"
#include <cstdint>
#include <cassert>
#include "Player.h"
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
            Scope(game::Game& game);
            static Scope initializeGlobalScope(game::Game& game);
            void step();                                // execute the next rule in the current scope
            void addNestedScope(const std::string& scopeName);
            void removeNestedScope(const std::string& scopeName);
            void addRules(std::vector<sg::Rule>& newRules);
        private:
            game::Game& gameRef;                                            // reference to the main game object    
            rule::RuleStack rules;                                          // stack of rules to be executed
            std::unordered_map<std::string, Scope> nestedScopes;       // map of nested scopes for parallel for
    };
}
