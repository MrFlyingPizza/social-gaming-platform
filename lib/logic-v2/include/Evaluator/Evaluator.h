#pragma once
#include <vector>
#include "Value.h"
#include "Spec.h"
#include <queue>
#include "ExpressionParser.h"
#include "Internal.h"
namespace evaluator{
    struct Evaluator{
        bool evaluateBooleanExpression(std::vector<parser::Expression> exprList, interpreter::Environment env);
        std::vector<parser::Value> evaluateListExpression(std::vector<parser::Expression> exprList, interpreter::Environment env);
        int evaluateIntegerExpression(std::vector<parser::Expression> exprList, interpreter::Environment env);
    };
}