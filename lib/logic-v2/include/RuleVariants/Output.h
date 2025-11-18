#pragma once
#include "Internal.h"

// Each struct is a stateless executor for its rule kind.
namespace interpreter::outops {

struct MessageRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};
struct ScoresRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};

}  // namespace interpreter::outops
