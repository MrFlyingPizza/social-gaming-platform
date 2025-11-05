#include "VariablesExpressions.h"

#include "AttributeKeys.h"

// TODO: implement expression evaluator, path writer, list/numeric attribute
namespace interpreter::varexp {

void execAssign(const sg::Rule& r, Context& cx) {
    auto itL = r.attrs.find(sg::attr::Left);
    auto itR = r.attrs.find(sg::attr::Right);
    if (itL == r.attrs.end()) {
        cx.out << "[assign] missing 'left'\n";
        return;
    }
    if (itR == r.attrs.end()) {
        cx.out << "[assign] missing 'right'\n";
        return;
    }

    const std::string left = itL->second.isString() ? itL->second.asString() : "<expr>";
    cx.out << "[assign] " << left << " <- "
           << (itR->second.isString() ? itR->second.asString() : "<expr>") << "\n";
}

}  // namespace interpreter::varexp
