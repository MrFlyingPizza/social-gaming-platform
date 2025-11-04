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

namespace scope_stack
{
    class ScopeStack
    {
        public:
            ScopeStack(const game::Game& game);
            void step();                                // execute the next rule in the current scope
            void pushScope(const sg::Map& newScope);
            void popScope();
        private:
            game::Game& gameRef;                                            // reference to the main game object    
            rule::RuleStack rules;                                          // stack of rules to be executed
            std::unordered_map<std::string, ScopeStack> nestedScopes;       // map of nested scopes for parallel for
    };
}
