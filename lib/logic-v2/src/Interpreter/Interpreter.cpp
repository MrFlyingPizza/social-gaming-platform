#include "Interpreter/Interpreter.h"

#include <utility>
#include <variant>

#include "Game/TranslateRules.h"

namespace interpreter {

// Helper that appends a rule and all its children to the program deque.
void appendRuleTree(const parser::Rule& r, std::deque<ExecNode>& program, int depth) {
    // Translate this rule node into a variant alternative.
    program.push_back(ExecNode{game::translateRule(r), depth});

    // Recursively process any nested rules in its body.
    for (auto& child : r.body) {
        appendRuleTree(child, program, depth + 1);
    }
}

Interpreter::Interpreter(const parser::GameSpec& spec, std::ostream& out)
    : spec_(spec), env_{}, out_(out) {}
/* program_ is populated by an explicit call to load() */

void Interpreter::load() {
    program_.clear();

    // Walk the entire tree of rules, not just the top-level list.
    for (auto& r : spec_.rules) {
        appendRuleTree(r, program_, 0);
    }
}

void Interpreter::run() {
    Context cx{env_, out_};

    while (!program_.empty()) {
        ExecNode nodeInfo = std::move(program_.front());
        program_.pop_front();

        cx.depth = nodeInfo.depth;

        std::visit(
            [&](auto& ruleObj) {
                using T = std::decay_t<decltype(ruleObj)>;
                if constexpr (std::is_same_v<T, std::monostate>) {
                    cx.indent();
                    cx.out << "<unhandled>\n";
                } else {
                    cx.indent();
                    ruleObj(cx); // call the rule's operator()(Context&)
                }
            },
            nodeInfo.rule);
    }
}

}  // namespace interpreter