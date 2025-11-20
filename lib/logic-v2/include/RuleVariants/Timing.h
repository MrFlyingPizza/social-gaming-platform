#pragma once

#include <iostream>

#include "Interpreter/Internal.h"

// Each struct is a stateless executor for its rule kind.
namespace rules::timing {

struct TimerRule {
    const parser::Rule* rule{nullptr};
    TimerRule() = default;
    explicit TimerRule(const parser::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] TimerRule\n";
    }
};

}  // namespace rules::timing
