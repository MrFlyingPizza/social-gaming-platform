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
#include "Scope.h"
namespace game
{
    class Game
    {
        public:
            Game(const size_t& ID, const sg::Value& name, const std::string gameFile);
            void addPlayer(const sg::Value& playerName);
            void removePlayer(const std::string& name);
            void endGame();
            void initializeGlobalScope();
            void startGame();
            void step();
            void addRules(std::vector<sg::Rule>& newRules, std::unordered_map<std::string, std::queue<sg::Value>> context);
            void addMessage(std::string msg);
            sg::Map getPlayerMap() const;
            sg::Map getConfigMap() const;
            //variable and constants flattened since they are the only maps that need to be searched for the map name
            sg::Map getFlattenedMap() const;
            sg::GameSpec& getSpec();
            bool running;
        private:
            sg::Map players;
            //store host name in case its useful in the future (maybe when game is abandoned, so we know to exit game?).
            std::string hostName;
            size_t gameID;
            std::queue<std::string> inbound, outbound;
            sg::GameSpec gameSpec;
            rule::RuleStack rules;
            std::string gameFile;

            // New, holds upper-most scope
            std::unique_ptr<scope::Scope> globalScope;
            rule::Evaluator evaluator;
    };
}
