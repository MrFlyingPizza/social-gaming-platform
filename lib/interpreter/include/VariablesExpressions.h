#pragma once
#include "Internal.h"

namespace interpreter::varexp {
void execAssign(const sg::Rule& r, Context& cx);
// TODO: implement expression evaluator, path writer, list/numeric attribute helpers.
}  // namespace interpreter::varexp
