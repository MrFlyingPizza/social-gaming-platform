#pragma once
#include "Internal.h"

// Each struct is a stateless executor for its rule kind.
namespace interpreter::timing {

struct TimerRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};

// OLD IMPLEMENTATIONS - TO BE REPLACED WITH VISITOR PATTERN
// void execTimer(const sg::Rule& r, Context& cx);

}  // namespace interpreter::timing
