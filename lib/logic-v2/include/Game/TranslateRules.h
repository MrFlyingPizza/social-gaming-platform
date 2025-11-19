#pragma once

#include <iostream>

// #include "GameSpec.h"
#include "Interpreter/RuleExecutor.h"
#include "Utils/RuleKind.h"

namespace game {

// Map a parsed sg::Rule (with a string "kind") to a concrete
// interpreter::RuleExecutor variant alternative.
interpreter::RuleExecutor translateRule(const sg::Rule& rule);

}  // namespace game