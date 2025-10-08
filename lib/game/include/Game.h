#include "../../logic/include/Value.h"
#include <cstdint>
#include <cassert>
#include "Player.h"

namespace game
{
    class Game
    {
        public:
            Game(const size_t& ID, const sg::Value& name);
            void addPlayer(const sg::Value& playerName);
            void removePlayer(const std::string& name);
        private:
            std::unordered_map<std::string, sg::Map> listOfPlayers;
            //store host name in case its useful in the future (maybe when game is abandoned, so we know to exit game?).
            std::string hostName;
            size_t gameID;
    };
}