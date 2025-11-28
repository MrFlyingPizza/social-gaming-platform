#pragma once

#include <iostream>

#include "Interpreter/Internal.h"

// Each struct is a stateless executor for its rule kind.
namespace rules::output {

struct MessageRule {
    const parser::Rule* rule{nullptr};
    MessageRule() = default;
    explicit MessageRule(const parser::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] MessageRule\n";
    }
};

struct ScoresRule {
    const parser::Rule* rule{nullptr};
    ScoresRule() = default;
    explicit ScoresRule(const parser::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] ScoresRule\n";
    }
};

}  // namespace rules::output
