#pragma once

#include <iostream>

#include "Interpreter/Internal.h"

// Each struct is a stateless executor for its rule kind.
namespace rules::listops {

struct ExtendRule {
    const sg::Rule* rule{nullptr};
    ExtendRule() = default;
    explicit ExtendRule(const sg::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] ExtendRule\n";
    }
};

struct ReverseRule {
    const sg::Rule* rule{nullptr};
    ReverseRule() = default;
    explicit ReverseRule(const sg::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] ReverseRule\n";
    }
};

struct ShuffleRule {
    const sg::Rule* rule{nullptr};
    ShuffleRule() = default;
    explicit ShuffleRule(const sg::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] ShuffleRule\n";
    }
};

struct SortRule {
    const sg::Rule* rule{nullptr};
    SortRule() = default;
    explicit SortRule(const sg::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] SortRule\n";
    }
};

struct DealRule {
    const sg::Rule* rule{nullptr};
    DealRule() = default;
    explicit DealRule(const sg::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] DealRule\n";
    }
};

struct DiscardRule {
    const sg::Rule* rule{nullptr};
    DiscardRule() = default;
    explicit DiscardRule(const sg::Rule* r) : rule(r) {}

    void operator()(interpreter::Context& cx) const {
        cx.out << "[visit] DiscardRule\n";
    }
};

}  // namespace rules::listops