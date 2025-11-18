#pragma once
#include "Internal.h"

// Each struct is a stateless executor for its rule kind.
namespace interpreter::ctrl {

struct ForRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};

struct ParallelForRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};

struct WhileRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};

struct InParallelRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};

struct MatchRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};

}  // namespace interpreter::ctrl
