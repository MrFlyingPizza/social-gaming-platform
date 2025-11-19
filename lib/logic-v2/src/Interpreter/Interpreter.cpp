#include <utility>
#include <variant>

#include "Interpreter/Interpreter.h"
#include "Game/TranslateRules.h" 

namespace interpreter {

// Helper that appends a rule and all its children to the program deque.
void appendRuleTree(const sg::Rule& r, std::deque<RuleExecutor>& program) {
    // Translate this rule node into a variant alternative.
    program.push_back(game::translateRule(r));

    // Recursively process any nested rules in its body.
    for (const auto& child : r.body) {
        appendRuleTree(child, program);
    }
}

Interpreter::Interpreter(const sg::GameSpec& spec, std::ostream& out)
    : spec_(spec),
      env_{},
      out_(out) {}
      /* program_ is populated by an explicit call to load() */

void Interpreter::load() {
    program_.clear();

    // Walk the entire tree of rules, not just the top-level list.
    for (const auto& r : spec_.rules) {
        appendRuleTree(r, program_);
    }
}

void Interpreter::run() {
    Context cx{env_, out_};

    while (!program_.empty()) {
        RuleExecutor exec = std::move(program_.front());
        program_.pop_front();

        std::visit(
            [&](auto& node) {
                using T = std::decay_t<decltype(node)>;
                if constexpr (std::is_same_v<T, std::monostate>) {
                    cx.out << "[attempted visit] <unhandled rule kind>\n";
                } else {
                    node(cx); // <- call the rule's operator()(Context&)
                }
            },
            exec);
    }
}

} // namespace interpreter