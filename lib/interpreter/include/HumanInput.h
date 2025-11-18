#pragma once
#include "Internal.h"

namespace interpreter::input {

struct InputChoiceRule {};
struct InputTextRule {};
struct InputRangeRule {};
struct InputVoteRule {};

// OLD IMPLEMENTATIONS - TO BE REPLACED WITH VISITOR PATTERN
// void execInput(const sg::Rule& r, Context& cx);
// other human input related operations that did not yet exist ...

}  // namespace interpreter::input
