#include "Evaluator/Evaluator.h"
#include <ranges>
#include <cassert>
#include "Game.h"
namespace evaluator{

    bool Evaluator::evaluateBooleanExpression(std::vector<parser::Expression> exprList, interpreter::Environment env){
        //check for negation
        bool negate = false;
        if (std::holds_alternative<Op>(exprList[0].node)){
            Op op = std::get<Op>(exprList[0].node);
            if(op == Op::Negate){
                negate = true;
            }
        }
        std::cerr << "[Evaluator] evaluateBooleanExpression called but is not implemented.\n";
        return false;
    };
    
    void Evaluator::addVariableToNode(Node& node, const Var& var, const interpreter::Environment& env){
        auto constIt = env.constants.find(var.name);
        auto varIt   = env.variables.find(var.name);
        if (constIt != env.constants.end()){
            node.val = constIt->second;
        }
        else if (varIt != env.variables.end()){
            node.val = varIt->second;
        }
        else{
            throw std::runtime_error("Unable to find list associated with variable name");
        }
    }

    void Evaluator::addIdentToNode(Node& node, const Ident& id, const interpreter::Environment& env){
        if (identKeywordToString(id) == sg::attribute_keys::Players){
            //set value to list of player maps
        }
        else if (identKeywordToString(id) == sg::attribute_keys::Configuration){
            //set value to config map where we store setup variables
        }
        else if (identKeywordToString(id) == sg::attribute_keys::Audience){
            //set value to list of audience maps
        }       
        else{
            throw std::runtime_error("Unable to find list associated with identifier");
        }
    }

    /*
        Creates an AST for list expressions so that they can be more easily evaluated.
    */
    std::unique_ptr<Node> Evaluator::createListTreeExpression(std::vector<parser::Expression> exprList, interpreter::Environment env){
        if(exprList.empty()){
            return nullptr;
        }

        auto root = std::make_unique<Node>();
        Node* current = root.get();

        for(size_t i = 0; i < exprList.size(); ++i) {
            parser::Expression& expr = exprList[i];
            auto node = std::make_unique<Node>();

            // Leaf node: variable, identifier, or literal
            if(auto var = std::get_if<Var>(&expr.node)) {
                addVariableToNode(*node, *var, env);
            }
            else if(auto ident = std::get_if<Ident>(&expr.node)) {
                addIdentToNode(*node, *ident, env);
            }
            else if(auto act = std::get_if<Action>(&expr.node)) {
                node->val = actionKeywordToString(*act); // store as string - handle later when evaluating tree
            }
            else if(auto intLit = std::get_if<int>(&expr.node)) {
                node->val = static_cast<int64_t>(*intLit);
            }

            // If this is the first node, set as root
            if(i == 0) {
                root = std::move(node);
                current = root.get();
                continue;
            }

            // Check if previous operator was a Dot
            if(auto prevOp = std::get_if<Op>(&exprList[i-1].node)) {
                if(*prevOp == Op::Dot) {
                    auto newRoot = std::make_unique<Node>();
                    newRoot->left = std::move(root);
                    newRoot->right = std::move(node);
                    newRoot->val = "Dot";
                    root = std::move(newRoot);
                    current = root->right.get();
                }
            }
        }
        return root;
    };

    std::vector<parser::Value> Evaluator::evaluateListExpression(std::vector<parser::Expression> exprList, interpreter::Environment env){
        // Stub: not implemented yet
        std::cerr << "[Evaluator] evaluateListExpression called but is not implemented.\n";
        return {}; // empty vector
    };
    
    int Evaluator::evaluateIntegerExpression(std::vector<parser::Expression> exprList, interpreter::Environment env){
        // Stub: not implemented yet
        std::cerr << "[Evaluator] evaluateIntegerExpression called but is not implemented.\n";
        return 0;
    };
}