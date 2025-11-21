#pragma once

#include <iostream>
#include <string>
#include <vector>

#include "Spec.h"
#include "Value.h"
#include "Expression.h"

namespace printers {

void printValue(const sg::Value& v, int indent = 0);
void printPairsPretty(const std::string& key, const sg::Value& val);
void printRuleValue(const sg::Value& val, int indent = 0);
void printRule(const sg::Rule& r, int indent = 0);
void printRules(const std::vector<sg::Rule>& rules);
void printConfig(const sg::Config& c);
void printAllParse(const sg::GameSpec& spec);
void printExpr(sg::Expression expr, int indent);

}  // namespace printers