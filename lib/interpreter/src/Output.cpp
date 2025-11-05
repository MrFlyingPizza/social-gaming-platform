#include "Output.h"

// TODO: implement output operations properly
namespace interpreter::outops {

void execMessage(const sg::Rule& r, Context& cx) {
    if (r.exprs.size() < 2) {
        cx.out << "[message] need [recipient, text]\n";
        return;
    }
    auto who = r.exprs[0];
    auto text = r.exprs[1];
    cx.out << "[message] to " << (who.isString() ? who.asString() : "<expr>") << ": "
           << (text.isString() ? text.asString() : "<string expr>") << "\n";
}

void execScores(const sg::Rule& r, Context& cx) {
    if (r.exprs.empty()) {
        cx.out << "[scores] need list of keys\n";
        return;
    }
    cx.out << "[scores] keys = ";
    const auto& e = r.exprs.front();
    if (e.isList()) {
        cx.out << "[";
        bool first = true;
        for (auto& k : e.asList()) {
            if (!first)
                cx.out << ", ";
            first = false;
            cx.out << (k.isString() ? k.asString() : "<expr>");
        }
        cx.out << "]\n";
    } else {
        cx.out << "<expr>\n";
    }
}

}  // namespace interpreter::outops
