#include "HumanInput.h"

#include "AttributeKeys.h"

// TODO: implement human input properly
namespace interpreter::hinput {

void execInput(const sg::Rule& r, Context& cx) {
    auto itKind = r.attrs.find(sg::attr::Kind);
    auto itTo = r.attrs.find(sg::attr::To);
    cx.out << "[input] kind="
           << (itKind != r.attrs.end() ? itKind->second.asString() : "<choice|text|range|vote>")
           << " to=" << (itTo != r.attrs.end() ? itTo->second.asString() : "<player expr>") << "\n";
    cx.out << "  (stub) prompt, collect, validate, write to target.\n";
}

}  // namespace interpreter::hinput
