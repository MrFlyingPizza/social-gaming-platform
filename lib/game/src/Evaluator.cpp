#include "Evaluator.h"
#include <ranges>
#include <cassert>

namespace rule{
    std::vector<sg::Value> Evaluator::evaluateListExpression(const std::string& listExpression, const game::Game& game){
        std::vector<std::string> parsedListExpression;
        std::string delimeters = ".()";
        parsedListExpression = splitExpression(listExpression, delimeters);
        assert(!parsedListExpression.empty());
        //first value is always the mapName, otherwise the expression is malformed
        std::string mapName = parsedListExpression[0];
        sg::Map map;
        map = findMap(mapName, game);
        //use this to store the value later thats found
        sg::Value v;
        std::vector<sg::Value> result;
        for(auto it = parsedListExpression.begin(); it != parsedListExpression.end(); ++it){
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
                    result.emplace_back(i);
                }
            }
        }
        return result;
    };
    int Evaluator::evaluateIntegerExpression(const std::string& intExpression, const game::Game& game){

    };
    bool Evaluator::evaluateBooleanExpression(const std::string& boolExpression, const game::Game& game){

    };
    sg::Map findMap(const std::string& mapName, const game::Game& game){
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
    std::vector<std::string> splitExpression(const std::string& str, const std::string& delimiters) {
        std::vector<std::string> result;
        size_t start = 0;

        while (start < str.size()) {
            size_t pos = str.find_first_of(delimiters, start);
            if (pos == std::string::npos) {
                result.push_back(str.substr(start));
                break;
            }
            if (pos > start)
                result.push_back(str.substr(start, pos - start));
            start = pos + 1;
        }
        return result;
    }
}