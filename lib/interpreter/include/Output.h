#pragma once
#include "Internal.h"

namespace interpreter::outops {

struct MessageRule {};
struct ScoresRule {};

// OLD IMPLEMENTATIONS - TO BE REPLACED WITH VISITOR PATTERN
// void execMessage(const sg::Rule& r, Context& cx);
// void execScores(const sg::Rule& r, Context& cx);

}  // namespace interpreter::outops
