#include "Value.h"
#include <cstdint>
#include <cassert>

namespace player{
    class Player {
        public:
            // Pre condition: Game has already verified that the name is unique!
            Player(const sg::Value& playerName) : name(playerName){
                assert(playerName.isString());
                //player always has their chosen player name mapped to "name"
                auto result = playerMap.insert({"name",playerName});
            }
            void removePlayerValue(const std::string& name){
                size_t removed = playerMap.erase({name});
                assert(removed != 0);
            }
            void addPlayerValue (const std::string& valName, const sg::Value& val){
                auto added = playerMap.insert({valName, val});
                assert(added.second);
            }
            void modifyPlayerValue (const std::string& valName, const sg::Value& val){
                auto found = playerMap.find(valName);
                assert(found != playerMap.end()); //ensure value even exists
                found->second = val;
            }
            const sg::Map getPlayerMap (){
                return playerMap;
            }
        private:
        //each player has a map which contains all of their data
            sg::Map playerMap;
            sg::Value name;
    };
}