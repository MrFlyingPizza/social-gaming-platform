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
            void startGame();
            void step();
            void addRules(std::vector<sg::Rule>& newRules);
            void addMessage(std::string msg);
            sg::GameSpec& getSpec();
            bool running;
        private:
            std::unordered_map<std::string, player::Player> players;
            //store host name in case its useful in the future (maybe when game is abandoned, so we know to exit game?).
            std::string hostName;
            size_t gameID;
            std::queue<std::string> inbound, outbound;
            sg::GameSpec gameSpec;
            rule::RuleStack rules;
            std::string gameFile;

            // New, holds upper-most scope
            scope::Scope globalScope;
    };
}
