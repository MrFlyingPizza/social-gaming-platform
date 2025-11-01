#include <vector>
#include "Value.h"
#include "Spec.h"
#include "Game.h"
namespace rule{
    struct Evaluator{
        std::vector<sg::Value> evaluateListExpression(const std::string& listExpression, const game::Game& game);
        int evaluateIntegerExpression(const std::string& intExpression, const game::Game& game);
        bool evaluateBooleanExpression(const std::string& boolExpression, const game::Game& game);
        std::vector<std::string> splitExpression(const std::string& str, const std::string& delimiters);
        //keywords require an action to be done and are not variables found inside a map
        sg::Map findMap(const std::string& mapName, const game::Game& game);
    };
}