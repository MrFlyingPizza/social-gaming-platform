#include "Evaluator.h"
#include <ranges>
#include <cassert>
#include "Game.h"
namespace rule{
    std::queue<sg::Value> Evaluator::evaluateListExpression(const std::string& listExpression, const game::Game& game){
        std::vector<std::string> parsedListExpression;
        std::string delimiters = ".(";
        parsedListExpression = splitListExpression(listExpression, delimiters);
        assert(!parsedListExpression.empty());
        //first value is always the mapName, otherwise the expression is malformed
        std::string mapName = parsedListExpression[0];
        sg::Map map;
        map = findMap(mapName, game);
        //use this to store the value later thats found
        sg::Value v;
        std::queue<sg::Value> result;
        for(auto it = parsedListExpression.begin(); it != parsedListExpression.end(); ++it){
            //left is map, right is a list within the left that you have to find using the left as a key
            if (*it == "elements"){
                std::string rightKey = *std::next(it);
                //special case where we must evaluate the right side instead
                if (rightKey == "collect"){
                    std::string freshVariable = *std::next(it, 2);
                    std::string booleanExpression = *std::next(it, 3);
                    //ensure they are valid.. they should be unless this is an invalid collect expression
                    assert(std::next(it, 2) != parsedListExpression.end() && std::next(it, 3) != parsedListExpression.end());
                    //we need context !!
                    bool check = evaluateBooleanExpression(booleanExpression, game);
                    for(auto& [key, val]: map){
                        if (rightKey == key){
                            v = val;
                            break;
                        }
                    }
                }
                else{
                    for(auto& [key, val]: map){
                        if (rightKey == key){
                            v = val;
                            break;
                        }
                    }
                }
            }
            //check for keywords - end of the expression
            //players.elements.collect(player, player.weapon = weapon.beats);
            if (*it == "collect"){

            }
            //rounds.upfrom(1) would have max = rounds, number = 1
            else if (*it == "upfrom"){
                std::string max = *std::prev(it);
                std::string number = *std::next(it);
                //search map for max
                for(auto& [key, val]: map){
                    if (max == key){
                        v = val;
                        break;
                    }
                }
                //in rps this creates list of round values from 1, 2 .. rounds which rounds is the max rounds set by the host
                for (int i = 0; i < v.asInt(); i++){
                    result.push(sg::Value{i});
                }
            }
        }
        return result;
    };
    int Evaluator::evaluateIntegerExpression(const std::string& intExpression, const game::Game& game){
        return 0;
    };
    bool Evaluator::evaluateBooleanExpression(const std::string& boolExpression, const game::Game& game){
        return false;
    };
    sg::Map Evaluator::findMap(const std::string& mapName, const game::Game& game){
        if(mapName == "players"){
            return game.getPlayerMap();
        }
        else if (mapName == "configuration"){
            return game.getConfigMap();
        }
        else{
            //find map in variables and constant map - should be in one of these
            for (auto& [key, val]: game.getFlattenedMap()){
                if (mapName == key){
                    assert(val.isMap());
                    return val.asMap();
                }
            }
        }
        throw std::runtime_error("Map not found: " + mapName);
    };
    std::vector<std::string> Evaluator::splitListExpression(const std::string& str, const std::string& delimiters) {
        std::vector<std::string> result;
        size_t start = 0;

        while (start < str.size()) {
            size_t pos = str.find_first_of(delimiters, start);
            if (pos == std::string::npos) {
                result.push_back(str.substr(start));
                break;
            }
            if (pos > start){
                std::string check = str.substr(start, pos - start);
                result.push_back(check);
                //special case so that we can have an ideal identifiable boolean expression
                if (check == "collect"){
                    result.push_back(str.substr(pos));
                    break;
                }
            }
            start = pos + 1;
        }
        return result;
    }
}