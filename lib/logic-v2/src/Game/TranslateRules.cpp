#include "Game/TranslateRules.h"

#include "RuleVariants/ControlStructures.h"
#include "RuleVariants/HumanInput.h"
#include "RuleVariants/ListOperations.h"
#include "RuleVariants/Output.h"
#include "RuleVariants/Timing.h"

namespace game {

interpreter::RuleExecutor translateRule(const parser::Rule& rule) {
    using interpreter::RuleKind;
    using interpreter::toRuleKind;

    const RuleKind kind = toRuleKind(rule.kind);

    switch (kind) {
        // Control
        case RuleKind::For:
            return rules::control::ForRule{&rule};
        case RuleKind::ParallelFor:
            return rules::control::ParallelForRule{&rule};
        case RuleKind::While:
            return rules::control::WhileRule{&rule};
        case RuleKind::InParallel:
            return rules::control::InParallelRule{&rule};
        case RuleKind::Match:
            return rules::control::MatchRule{&rule};
        case RuleKind::Case:
            return rules::control::CaseRule{&rule};
        case RuleKind::Assign:
            return rules::control::AssignRule{&rule};

        // List operations
        case RuleKind::Extend:
            return rules::listops::ExtendRule{&rule};
        case RuleKind::Reverse:
            return rules::listops::ReverseRule{&rule};
        case RuleKind::Shuffle:
            return rules::listops::ShuffleRule{&rule};
        case RuleKind::Sort:
            return rules::listops::SortRule{&rule};
        case RuleKind::Deal:
            return rules::listops::DealRule{&rule};
        case RuleKind::Discard:
            return rules::listops::DiscardRule{&rule};

        // Timing
        case RuleKind::Timer:
            return rules::timing::TimerRule{&rule};

        // Human input (single kind "input")
        case RuleKind::Input:
            return rules::input::InputRule{&rule};

        // Output
        case RuleKind::Message:
            return rules::output::MessageRule{&rule};
        case RuleKind::Scores:
            return rules::output::ScoresRule{&rule};

        // Unknown / monostate
        case RuleKind::Unknown:
        default:
            return std::monostate{};
    }
}

}  // namespace game
