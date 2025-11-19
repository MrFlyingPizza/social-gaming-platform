#pragma once

#include <iostream>

#include "Interpreter/Internal.h"

// Each struct is a stateless executor for its rule kind.
namespace rules::control {

struct ForRule {
    // Pointer to the original parsed rule node (for future use).
    const sg::Rule* rule{nullptr};

    // Default constructor – needed so ForRule can be default-constructed
    // inside std::variant and containers.
    ForRule() = default;

    // Explicit constructor taking a pointer to the sg::Rule this
    // ForRule instance corresponds to.
    explicit ForRule(const sg::Rule* r) : rule(r) {}

    // The "visitor" function: this is what std::visit calls when the
    // variant currently holds a ForRule.
    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] ForRule\n";
    }
};

struct ParallelForRule {
    const sg::Rule* rule{nullptr};
    ParallelForRule() = default;
    explicit ParallelForRule(const sg::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] ParallelForRule\n";
    }
};

struct WhileRule {
    const sg::Rule* rule{nullptr};
    WhileRule() = default;
    explicit WhileRule(const sg::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] WhileRule\n";
    }
};

struct InParallelRule {
    const sg::Rule* rule{nullptr};
    InParallelRule() = default;
    explicit InParallelRule(const sg::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] InParallelRule\n";
    }
};

struct MatchRule {
    const sg::Rule* rule{nullptr};
    MatchRule() = default;
    explicit MatchRule(const sg::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] MatchRule\n";
    }
};

// Case is related to MatchRule and represents individual cases within a match statement
struct CaseRule {
    const sg::Rule* rule{nullptr};

    CaseRule() = default;
    explicit CaseRule(const sg::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] CaseRule\n";
    }
};

// assign is a "core" statement rule (like for, while, match), not a list op, IO, or timing rule
struct AssignRule {
    const sg::Rule* rule{nullptr};

    AssignRule() = default;
    explicit AssignRule(const sg::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] AssignRule\n";
    }
};

}  // namespace rules::control
