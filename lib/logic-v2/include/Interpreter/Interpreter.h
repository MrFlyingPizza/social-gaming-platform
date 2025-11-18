#pragma once
#include <functional>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

#include "ControlStructures.h"
#include "HumanInput.h"
#include "Internal.h"
#include "ListOperations.h"
#include "Output.h"
#include "RuleKind.h"
#include "Spec.h"
#include "Timing.h"
#include "Value.h"

// This file and its contents define the RuleKind enum and related utilities.
//TODO: It should probably be moved into some constants or utils header in the future.
namespace interpreter {

// All possible rule executors used by the interpreter.
// Each type is a functor: void operator()(const sg::Rule&, Context&) const;
using RuleExecutor = std::variant<
    // Monostate for unknown/unhandled rules
    std::monostate,
    // Control structures
    ctrl::ForRule,
    ctrl::ParallelForRule,
    ctrl::WhileRule,
    ctrl::InParallelRule,
    ctrl::MatchRule,
    // List operations
    listops::ExtendRule,
    listops::ReverseRule,
    listops::ShuffleRule,
    listops::SortRule,
    listops::DealRule,
    listops::DiscardRule,
    // Timing
    timing::TimerRule,
    // Human input
    input::InputChoiceRule,
    input::InputTextRule,
    input::InputRangeRule,
    input::InputVoteRule,
    // Output
    outops::MessageRule,
    outops::ScoresRule
>;

// A single item in the "program": a rule plus its bound executor.
struct ProgItem {
    const sg::Rule* rule;  // pointer stays valid as long as Spec lives
    RuleExecutor exec;
    RuleKind kind;  // kept for debug/logging; optional but handy
};

class Interpreter {
  public:
    explicit Interpreter(const sg::GameSpec& spec, std::ostream& out = std::cout);

    void load();  // stage top-level rules
    void run();   // run all (blocking)

    Environment& env();

  private:
    const sg::GameSpec& spec_;
    Environment env_;
    std::ostream& out_;
    std::vector<ProgItem> program_;  // stack-like program

    void dispatch(const ProgItem& item, Context& cx);
    static void pushBodyFront(std::vector<ProgItem>& prog, const std::vector<sg::Rule>& body);
};

}  // namespace interpreter
