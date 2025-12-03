// Logic v2 Scope.h

#pragma once
#include "Parser/Value.h"
#include <cstdint>
#include <cassert>
#include <cstdint>
#include <queue>
#include <stack>
#include "Parser/Spec.h"
#include "Interpreter/Interpreter.h"
#include <memory>
#include "Game/Game.h"

namespace scope
{

    using GameContext = std::unordered_map<std::string, std::shared_ptr<parser::Value>>;

    class Scope
    {
        public:
            Scope(game::Game& game, interpreter::Interpreter& interp);
            Scope(game::Game& game, Scope* parent, interpreter::Interpreter& parentInterp);
            virtual void step();                                // execute the next rule in the current scope
            void addNestedScope(const std::string& scopeName);
            void removeNestedScope(const std::string& scopeName);
            void addVariable(const std::string& name, const parser::Value& value);
            bool isFinished() const { return finished; };
            void setFinished(bool val) { finished = val; };
            const parser::Value getVariable(const std::string& name) const;
            void updateVariable(const std::string& name, const parser::Value& value);

            Scope* getNestedScope(const std::string& name) const;
            std::unordered_map<std::string, std::unique_ptr<Scope>>& getChildScopesMap() { return childScopes; };
        private:
            game::Game& gameRef;                                            // reference to the main game object                                            // stack of rules to be executed
            interpreter::Interpreter interpreter;
            std::unordered_map<std::string, std::unique_ptr<Scope>> childScopes;
            GameContext scopeVariables;                                         // variables specific to this scope
            Scope* parentScope = nullptr;                                   // pointer to the parent scope (nullptr for global scope)
            bool finished = false;                                          // indicates if this scope has finished executing all its rules
    };
}
