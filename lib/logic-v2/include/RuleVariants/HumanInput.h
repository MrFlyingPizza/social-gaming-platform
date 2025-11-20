#pragma once

#include <iostream>

#include "Interpreter/Internal.h"

// Each struct is a stateless executor for its rule kind.
namespace rules::input {

// Single rule type for all human input cases.
// Grammar-level differences can be handled later inside this one struct.
struct InputRule {
    const parser::Rule* rule{nullptr};

    InputRule() = default;
    explicit InputRule(const parser::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] InputRule\n";
    }
};

}  // namespace rules::input
