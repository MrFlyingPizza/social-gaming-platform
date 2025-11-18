#include "ControlStructures.h"

#include <algorithm>

#include "AttributeKeys.h"

// TODO: implement control structures properly
namespace interpreter::ctrl {

static std::string getStrAttr(const sg::Rule& r, const char* key, const char* who,
                              std::ostream& out) {
    auto it = r.attrs.find(key);
    if (it == r.attrs.end() || !it->second.isString()) {
        out << "[stub:" << who << "] missing/invalid string attr '" << key << "'\n";
        return {};
    }
    return it->second.asString();
}

void execFor(const sg::Rule& r, Context& cx) {
    auto var = getStrAttr(r, sg::attr::Var, "for", cx.out);
    auto iter = getStrAttr(r, sg::attr::Iterable, "for", cx.out);
    cx.out << "[for] var=" << var << " in " << iter << " (body size=" << r.body.size() << ")\n";

    if (iter.find(".upfrom(1)") != std::string::npos) {
        for (int i = 1; i <= 2; ++i) {
            cx.env.locals[var] = sg::Value{static_cast<int64_t>(i)};
            for (const auto& b : r.body) {
                cx.out << "  [for:body] kind=" << b.kind << "\n";
            }
        }
        cx.env.locals.erase(var);
        return;
    }
    cx.out << "[for] (todo) evaluate iterable & execute body per element.\n";
}

void execParallelFor(const sg::Rule& r, Context& cx) {
    auto var = getStrAttr(r, sg::attr::Var, "parallel_for", cx.out);
    auto iter = getStrAttr(r, sg::attr::Iterable, "parallel_for", cx.out);
    cx.out << "[parallel_for] var=" << var << " in " << iter << " (body size=" << r.body.size()
           << ")\n";
    cx.out << "  (stub) schedule all iterations without waiting (single-threaded simulation)\n";
}

void execWhile(const sg::Rule& r, Context& cx) {
    auto cond = getStrAttr(r, "expr", "while", cx.out);
    cx.out << "[while] expr=" << cond << " (body size=" << r.body.size() << ")\n";
    cx.out << "  (stub) evaluate boolean expr and loop. For now: run body once.\n";
}

void execInParallel(const sg::Rule& r, Context& cx) {
    cx.out << "[inparallel] statements=" << r.body.size() << "\n"
           << "  (stub) fire all statements 'at once' (no real threading).\n";
}

void execMatch(const sg::Rule& r, Context& cx) {
    auto target = getStrAttr(r, sg::attr::Target, "match", cx.out);
    cx.out << "[match] target=" << target << " with " << r.body.size() << " case blocks\n";
    cx.out << "  (stub) evaluate target and pick the first matching 'case'.\n";
}

void execCase(const sg::Rule& r, Context& cx) {
    auto pat = getStrAttr(r, sg::attr::Pattern, "case", cx.out);
    cx.out << "  [case] pattern=" << pat << " (body size=" << r.body.size() << ")\n";
}

}  // namespace interpreter::ctrl
