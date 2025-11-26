#pragma once

#include <variant>

#include "RuleVariants/ControlStructures.h"
#include "RuleVariants/HumanInput.h"
#include "RuleVariants/ListOperations.h"
#include "RuleVariants/Output.h"
#include "RuleVariants/Timing.h"

namespace interpreter {

using RuleExecutor =
    std::variant<std::monostate,
                 // Control structures
                 rules::control::ForRule, rules::control::ParallelForRule,
                 rules::control::WhileRule, rules::control::InParallelRule,
                 rules::control::MatchRule, rules::control::CaseRule, rules::control::AssignRule,
                 // List operations
                 rules::listops::ExtendRule, rules::listops::ReverseRule,
                 rules::listops::ShuffleRule, rules::listops::SortRule, rules::listops::DealRule,
                 rules::listops::DiscardRule,
                 // Human input (single type)
                 rules::input::InputRule,
                 // Output
                 rules::output::MessageRule, rules::output::ScoresRule,
                 // Timing
                 rules::timing::TimerRule>;

// ExecNode holds a RuleExecutor and its depth in the rule tree.
struct ExecNode {
    RuleExecutor rule;
    int depth = 0;
};

}  // namespace interpreter
