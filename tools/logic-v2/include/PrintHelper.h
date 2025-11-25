#pragma once

#include <iostream>
#include <string>
#include <vector>

#include "Parser/Spec.h"
#include "Parser/Value.h"
#include "Parser/ExpressionParser.h"

namespace print_helpers {

void printValue(const parser::Value& v, int indent = 0);
void printPairsPretty(const std::string& key, const parser::Value& val);
void printRuleValue(const parser::Value& val, int indent = 0);
void printRule(const parser::Rule& r, int indent = 0);
void printRules(const std::vector<parser::Rule>& rules);
void printConfig(const parser::Config& c);
void printAllParse(const parser::GameSpec& spec);
void printExpr(parser::Expression expr, int indent);

}  // namespace print_helpers