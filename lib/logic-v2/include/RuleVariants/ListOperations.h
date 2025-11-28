#pragma once

#include <iostream>

#include "Interpreter/Internal.h"

// Each struct is a stateless executor for its rule kind.
namespace rules::listops {

struct ExtendRule {
    const parser::Rule* rule{nullptr};
    ExtendRule() = default;
    explicit ExtendRule(const parser::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] ExtendRule\n";
    }
};

struct ReverseRule {
    const parser::Rule* rule{nullptr};
    ReverseRule() = default;
    explicit ReverseRule(const parser::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] ReverseRule\n";
    }
};

struct ShuffleRule {
    const parser::Rule* rule{nullptr};
    ShuffleRule() = default;
    explicit ShuffleRule(const parser::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] ShuffleRule\n";
    }
};

struct SortRule {
    const parser::Rule* rule{nullptr};
    SortRule() = default;
    explicit SortRule(const parser::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] SortRule\n";
    }
};

struct DealRule {
    const parser::Rule* rule{nullptr};
    DealRule() = default;
    explicit DealRule(const parser::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] DealRule\n";
    }
};

struct DiscardRule {
    const parser::Rule* rule{nullptr};
    DiscardRule() = default;
    explicit DiscardRule(const parser::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] DiscardRule\n";
    }
};

}  // namespace rules::listops