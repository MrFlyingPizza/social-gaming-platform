#include "Interpreter.h"

#include "ControlStructures.h"
#include "HumanInput.h"
#include "ListOperations.h"
#include "Output.h"
#include "Timing.h"
#include "VariablesExpressions.h"

namespace interpreter {

Interpreter::Interpreter(const sg::GameSpec& spec, std::ostream& out) : spec_(spec), out_(out) {
    env_.constants = spec_.constants;
    env_.variables = spec_.variables;
}


void Interpreter::load() {
    program_.clear();
    program_.reserve(spec_.rules.size());
    for (auto it = spec_.rules.rbegin(); it != spec_.rules.rend(); ++it) {
        program_.push_back(ProgItem{*it, toRuleKind(it->kind)});
    }
}

void Interpreter::run() {
    Context cx{env_, out_};
    while (!program_.empty()) {
        auto item = program_.back();
        program_.pop_back();
        dispatch(item, cx);
    }
}

Environment& Interpreter::env() {
    return env_;
}

void Interpreter::dispatch(const ProgItem& item, Context& cx) {
    // using RK = RuleKind;
    const auto& r = item.rule;

    switch (item.kind) {
        // Control structures
        case RuleKind::For:
            ctrl::execFor(r, cx);
            break;
        case RuleKind::ParallelFor:
            ctrl::execParallelFor(r, cx);
            break;
        case RuleKind::While:
            ctrl::execWhile(r, cx);
            break;
        case RuleKind::InParallel:
            ctrl::execInParallel(r, cx);
            break;
        case RuleKind::Match:
            ctrl::execMatch(r, cx);
            break;
        case RuleKind::Case:
            ctrl::execCase(r, cx);
            break;

        // List operations
        case RuleKind::Extend:
            listops::execExtend(r, cx);
            break;
        case RuleKind::Reverse:
            listops::execReverse(r, cx);
            break;
        case RuleKind::Shuffle:
            listops::execShuffle(r, cx);
            break;
        case RuleKind::Sort:
            listops::execSort(r, cx);
            break;
        case RuleKind::Deal:
            listops::execDeal(r, cx);
            break;
        case RuleKind::Discard:
            listops::execDiscard(r, cx);
            break;

        // Timing
        case RuleKind::Timer:
            timing::execTimer(r, cx);
            break;

        // Human input
        case RuleKind::Input:
            hinput::execInput(r, cx);
            break;

        // Output Operations
        case RuleKind::Message:
            outops::execMessage(r, cx);
            break;
        case RuleKind::Scores:
            outops::execScores(r, cx);
            break;

        // Variables & expressions
        case RuleKind::Assign:
            varexp::execAssign(r, cx);
            break;

        default:
            cx.out << "[Interpreter] Unknown rule kind: " << r.kind << "\n";
            break;
    }
}

void Interpreter::pushBodyFront(std::vector<ProgItem>& prog, const std::vector<sg::Rule>& body) {
    for (auto it = body.rbegin(); it != body.rend(); ++it) {
        prog.push_back(ProgItem{*it, toRuleKind(it->kind)});
    }
}

}  // namespace interpreter
