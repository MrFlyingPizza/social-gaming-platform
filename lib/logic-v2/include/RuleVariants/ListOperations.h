#pragma once
#include "Internal.h"

// Each struct is a stateless executor for its rule kind.
namespace interpreter::listops {

struct ExtendRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};
struct ReverseRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};
struct ShuffleRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};
struct SortRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};
struct DealRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};
struct DiscardRule {
    void operator()(const sg::Rule& r, Context& cx) const;
};

}  // namespace interpreter::listops
