#include "Player.h"

namespace player {
    // Pre condition: Game has already verified that the name is unique!
    Player::Player(const sg::Value& playerName, sg::Map&& map) : name(playerName), playerMap(map){
        assert(playerName.isString());
        //player always has their chosen player name mapped to "name"
        auto result = playerMap.insert({"name",playerName});
    }
    //if for whatever reason we no longer need that value
    void Player::removePlayerValue(const std::string& name){
        size_t removed = playerMap.erase({name});
        assert(removed != 0);
    }
    //in the future this will be indirectly called by perPlayer being parsed
    void Player::addPlayerValue (const std::string& valName, const sg::Value& val){
        auto added = playerMap.insert({valName, val});
        assert(added.second);
    }
    //ex: player wins 0->1 
    void Player::modifyPlayerValue (const std::string& valName, const sg::Value& val){
        auto found = playerMap.find(valName);
        assert(found != playerMap.end()); //ensure value even exists
        found->second = val;
    }
}