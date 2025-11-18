#pragma once
#include <string>
#include <unordered_map>

// This file and its contents define the RuleKind enum and related utilities.
//TODO: It should probably be moved into some constants or utils header in the future.
namespace interpreter {

enum class RuleKind {
    Unknown,
    // Control structures
    For,
    ParallelFor,
    While,
    InParallel,
    Match,
    Case,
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
    // Variables / Expressions
    Assign
};

inline RuleKind toRuleKind(const std::string& s) {
    static const std::unordered_map<std::string, RuleKind> LUT = {
        {"for", RuleKind::For},
        {"parallel_for", RuleKind::ParallelFor},
        {"while", RuleKind::While},
        {"in_parallel", RuleKind::InParallel},
        {"match", RuleKind::Match},
        {"case", RuleKind::Case},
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
        {"assign", RuleKind::Assign},
    };
    if (auto it = LUT.find(s); it != LUT.end())
        return it->second;
    return RuleKind::Unknown;
}

inline const char* toString(RuleKind k) {
    switch (k) {
        case RuleKind::For:
            return "for";
        case RuleKind::ParallelFor:
            return "parallel_for";
        case RuleKind::While:
            return "while";
        case RuleKind::InParallel:
            return "in_parallel";
        case RuleKind::Match:
            return "match";
        case RuleKind::Case:
            return "case";
        case RuleKind::Extend:
            return "extend";
        case RuleKind::Reverse:
            return "reverse";
        case RuleKind::Shuffle:
            return "shuffle";
        case RuleKind::Sort:
            return "sort";
        case RuleKind::Deal:
            return "deal";
        case RuleKind::Discard:
            return "discard";
        case RuleKind::Timer:
            return "timer";
        case RuleKind::Input:
            return "input";
        case RuleKind::Message:
            return "message";
        case RuleKind::Scores:
            return "scores";
        case RuleKind::Assign:
            return "assign";
        default:
            return "unknown";
    }
}

}  // namespace interpreter
