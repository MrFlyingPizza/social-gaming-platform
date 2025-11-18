#pragma once
#include "Internal.h"

// Each struct is a stateless executor for its rule kind.
namespace interpreter::input {

struct InputChoiceRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};
struct InputTextRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};
struct InputRangeRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};
struct InputVoteRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};

// OLD IMPLEMENTATIONS - TO BE REPLACED WITH VISITOR PATTERN
// void execInput(const sg::Rule& r, Context& cx);
// other human input related operations that did not yet exist ...

}  // namespace interpreter::input
