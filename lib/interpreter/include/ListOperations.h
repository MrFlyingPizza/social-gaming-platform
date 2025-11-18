#pragma once
#include "Internal.h"

namespace interpreter::listops {

struct ExtendRule {};
struct ReverseRule {};
struct ShuffleRule {};
struct SortRule {};
struct DealRule {};
struct DiscardRule {};

// OLD IMPLEMENTATIONS - TO BE REPLACED WITH VISITOR PATTERN
// void execExtend(const sg::Rule& r, Context& cx);
// void execReverse(const sg::Rule& r, Context& cx);
// void execShuffle(const sg::Rule& r, Context& cx);
// void execSort(const sg::Rule& r, Context& cx);
// void execDeal(const sg::Rule& r, Context& cx);
// void execDiscard(const sg::Rule& r, Context& cx);

}  // namespace interpreter::listops
