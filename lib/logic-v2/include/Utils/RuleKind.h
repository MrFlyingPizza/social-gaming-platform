#pragma once
#include <string>
#include <unordered_map>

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
};

inline RuleKind toRuleKind(const std::string& s) {
    static const std::unordered_map<std::string, RuleKind> LUT = {
        {"for", RuleKind::For},
        {"parallel_for", RuleKind::ParallelFor},
        {"while", RuleKind::While},
        {"in_parallel", RuleKind::InParallel},
        {"match", RuleKind::Match},
        {"extend", RuleKind::Extend},
        {"reverse", RuleKind::Reverse},
        {"shuffle", RuleKind::Shuffle},
        {"sort", RuleKind::Sort},
        {"deal", RuleKind::Deal},
        {"discard", RuleKind::Discard},
        {"timer", RuleKind::Timer},
        {"input", RuleKind::Input},
        {"message", RuleKind::Message},
        {"scores", RuleKind::Scores},
    };
    if (auto it = LUT.find(s); it != LUT.end())
        return it->second;
    return RuleKind::Unknown;
}

}  // namespace interpreter
