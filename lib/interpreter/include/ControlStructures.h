#pragma once
#include "Internal.h"

namespace interpreter::ctrl {

struct ForRule {};
struct ParallelForRule {};
struct WhileRule {};
struct InParallelRule {};
struct MatchRule {};
struct ForRule {};

// OLD IMPLEMENTATIONS - TO BE REPLACED WITH VISITOR PATTERN
// void execFor(const sg::Rule& r, Context& cx);
// void execParallelFor(const sg::Rule& r, Context& cx);
// void execWhile(const sg::Rule& r, Context& cx);
// void execInParallel(const sg::Rule& r, Context& cx);
// void execMatch(const sg::Rule& r, Context& cx);

}  // namespace interpreter::ctrl
