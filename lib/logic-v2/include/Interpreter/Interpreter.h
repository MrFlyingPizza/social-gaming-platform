#pragma once

#include <deque>
#include <ostream>

#include "Internal.h"
#include "RuleExecutor.h"
#include "Utils/RuleKind.h"

namespace interpreter {

class Interpreter {
  public:
    // Construct an interpreter over a parsed GameSpec.
    // Note: we don't automatically load() in the constructor, to mirror
    // your existing InterpreterDemo flow.
    Interpreter(const sg::GameSpec& spec, std::ostream& out);

    // Populate the program_ deque with translated rules.
    void load();

    // Run all rules once, in order. For now, each rule just prints its name.
    void run();

    // Access to environment if needed later.
    Environment& env() {
        return env_;
    }

  private:
    const sg::GameSpec& spec_;
    Environment env_;
    std::ostream& out_;
    // ExecNode = RuleExecutor + depth of execution
    std::deque<ExecNode> program_;
};

}  // namespace interpreter
