#include "../../logic/include/Value.h"
#include <cstdint>
#include <cassert>

namespace player{
    class Player {
        public:
            Player(const sg::Value& playerName, sg::Map&& map);
            void removePlayerValue(const std::string& name);
            void addPlayerValue (const std::string& valName, const sg::Value& val);
            void modifyPlayerValue (const std::string& valName, const sg::Value& val);
        private:
        //each player has a map which contains all of their data
            sg::Map playerMap;
            sg::Value name;
    };
}