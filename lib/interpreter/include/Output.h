#pragma once
#include "Internal.h"

namespace interpreter::outops {
void execMessage(const sg::Rule& r, Context& cx);
void execScores(const sg::Rule& r, Context& cx);
}  // namespace interpreter::outops
