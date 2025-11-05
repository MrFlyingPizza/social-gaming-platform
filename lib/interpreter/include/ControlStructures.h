#pragma once
#include "Internal.h"

namespace interpreter::ctrl {
void execFor(const sg::Rule& r, Context& cx);
void execParallelFor(const sg::Rule& r, Context& cx);
void execWhile(const sg::Rule& r, Context& cx);
void execInParallel(const sg::Rule& r, Context& cx);
void execMatch(const sg::Rule& r, Context& cx);
void execCase(const sg::Rule& r, Context& cx);
}  // namespace interpreter::ctrl
