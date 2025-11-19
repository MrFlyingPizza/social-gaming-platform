#pragma once
#include <string>
#include <unordered_map>

#include "Utils/AttributeKeys.h"

// This file and its contents define the RuleKind enum and related utilities.
namespace interpreter {

enum class RuleKind {
    Unknown,
    // Control structures
    For,
    ParallelFor,
    While,
    InParallel,
    Match,
    Case,  // related to Match
    // List operations
    Extend,
    Reverse,
    Shuffle,
    Sort,
    Deal,
    Discard,
    // Timing
    Timer,
    // Human input
    Input,
    // Output
    Message,
    Scores,
    // State update / assignment
    Assign,
};

inline RuleKind toRuleKind(const std::string& s) {
    static const std::unordered_map<std::string, RuleKind> LUT = {
        {sg::attribute_keys::ForLoop, RuleKind::For},
        {sg::attribute_keys::ParallelFor, RuleKind::ParallelFor},
        {sg::attribute_keys::WhileLoop, RuleKind::While},
        {sg::attribute_keys::InParallel, RuleKind::InParallel},
        {sg::attribute_keys::Match, RuleKind::Match},
        {sg::attribute_keys::Case, RuleKind::Case},
        {sg::attribute_keys::Extend, RuleKind::Extend},
        {sg::attribute_keys::Reverse, RuleKind::Reverse},
        {sg::attribute_keys::Shuffle, RuleKind::Shuffle},
        {sg::attribute_keys::Sort, RuleKind::Sort},
        {sg::attribute_keys::Deal, RuleKind::Deal},
        {sg::attribute_keys::Discard, RuleKind::Discard},
        {sg::attribute_keys::Timer, RuleKind::Timer},
        {sg::attribute_keys::Input, RuleKind::Input},
        {sg::attribute_keys::Message, RuleKind::Message},
        {sg::attribute_keys::Scores, RuleKind::Scores},
        {sg::attribute_keys::Assign, RuleKind::Assign},
    };
    if (auto it = LUT.find(s); it != LUT.end())
        return it->second;
    return RuleKind::Unknown;
}

}  // namespace interpreter
