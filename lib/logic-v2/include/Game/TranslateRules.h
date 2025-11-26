#pragma once

#include <iostream>

#include "Interpreter/RuleExecutor.h"
#include "Utils/RuleKind.h"

namespace game {

// Map a parsed parser::Rule (with a string "kind") to a concrete
// interpreter::RuleExecutor variant alternative.
interpreter::RuleExecutor translateRule(const parser::Rule& rule);

}  // namespace game