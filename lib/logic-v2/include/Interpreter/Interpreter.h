#pragma once

#include <deque>
#include <ostream>

#include "Interpreter/Internal.h"
#include "Interpreter/RuleExecutor.h"
#include "Utils/RuleKind.h"

namespace interpreter {

class Interpreter {
  public:
    // Construct an interpreter over a parsed GameSpec.
    // Note: we don't automatically load() in the constructor, to mirror
    // your existing InterpreterDemo flow.
    Interpreter(const parser::GameSpec& spec, std::ostream& out);

    // Populate the program_ deque with translated rules.
    void load();

    // Run all rules once, in order. For now, each rule just prints its name.
    void run();

    // Access to environment if needed later.
    Environment& env() {
        return env_;
    }

  private:
    // Storage & Reference to the parsed game spec.
    const parser::GameSpec& spec_;

    // Execution environment: constants, variables, players, audience, locals.
    // Initialized from spec_ and used during interpretation.
    Environment env_;

    // Output stream for rule debug/log output.
    std::ostream& out_;

    // Holds the program: a deque of rules to execute.
    // `ExecNode` = Variant of Rule Structs + depth of execution
    std::deque<ExecNode> program_;
};

}  // namespace interpreter
