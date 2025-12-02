#pragma once

#include <deque>
#include <ostream>
#include <queue>

#include "Interpreter/Internal.h"
#include "Interpreter/RuleExecutor.h"
#include "Utils/RuleKind.h"

namespace interpreter {

    struct ExecNode;

    class Interpreter {
    public:
        // Construct an interpreter over a parsed GameSpec.
        Interpreter(const parser::GameSpec& spec, std::ostream& out);

        // Direct access to environment
        Environment& env() { return env_; }
        const Environment& env() const { return env_; }

        // Access to output stream
        std::ostream& out() { return out_; }

        // Build the flattened rule execution program
        void load();

        // Execute all rules in program_ using the provided context
        void run();

        // Take the outbound event queue produced by the last run
        std::queue<OutboundEvent> takeOutbound() {
            return std::move(outbound_);
        }

    private:
        const parser::GameSpec& spec_;
        std::ostream& out_;

        Environment env_;               // live interpreter environment
        std::deque<ExecNode> program_;  // flattened list of rule executions

        // Queue populated at the end of run() by moving Context.outbound into this
        std::queue<OutboundEvent> outbound_;
    };

}  // namespace interpreter
