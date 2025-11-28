#include "Evaluator/Evaluator.h"
#include <ranges>
#include <cassert>
#include "Game.h"
namespace evaluator{
    bool Evaluator::evaluateBooleanExpression(std::vector<parser::Expression> exprList, interpreter::Environment env){
        //we can then use the environment to access players, audience, etc.
        for(size_t i = 0; i < exprList.size(); i++){
            parser::Expression currentExpr = exprList[i];
            // Check if node is an Operator
            if (std::holds_alternative<parser::Operator>(currentExpr.node)) {
                parser::Operator op = std::get<parser::Operator>(currentExpr.node);
                if (op == parser::Operator::Dot) {
                    //checking for nextExpr in prevExpr, but first we have to evaluate prevExpr
                    parser::Expression prevExpr = exprList[i-1];
                    parser::Expression nextExpr = exprList[i+1];
                    auto prevVar = std::get_if<parser::VariableName>(&prevExpr.node);
                    auto nextVar = std::get_if<parser::VariableName>(&nextExpr.node);
                    if (prevVar && nextVar) {
                        if (prevVar->name == "player"){
                            for(size_t i = 0; i < env.players.size(); i ++){
                                // env.players.at(i).
                            }
                        }
                        else if (prevVar->name =="audience"){
                            //will implement later when audience is relevant or after evaluator is complete
                        }
                        //has to be a variable or constant
                        else{
                            auto itPrev = env.constants.find(prevVar->name);
                            if (itPrev != env.constants.end()) {
                                //exists in constants
                            }
                            else{
                                itPrev = env.variables.find(prevVar->name);
                                if (itPrev != env.variables.end()) {
                                    
                                }
                            }
                        }
                    }
                    else {
                        throw std::runtime_error("Invalid dot expression!"); 
                    }
                }
            }
        }
    };
    std::vector<parser::Value> Evaluator::evaluateListExpression(std::vector<parser::Expression> exprList, interpreter::Environment env){

    };
    int Evaluator::evaluateIntegerExpression(std::vector<parser::Expression> exprList, interpreter::Environment env){

    };
}