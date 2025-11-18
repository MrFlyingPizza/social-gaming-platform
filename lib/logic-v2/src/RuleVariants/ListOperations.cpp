#include "ListOperations.h"

#include <algorithm>
#include <random>

#include "AttributeKeys.h"

// TODO: implement list operations properly
namespace interpreter::listops {

static std::string getTargetListName(const sg::Rule& r, std::ostream& out,
                                     const char* who = "listop") {
    if (!r.exprs.empty() && r.exprs[0].isString())
        return r.exprs[0].asString();
    auto it = r.attrs.find(sg::attr::List);
    if (it != r.attrs.end() && it->second.isString())
        return it->second.asString();
    out << "[stub:" << who << "] missing target list name\n";
    return {};
}

void execExtend(const sg::Rule& r, Context& cx) {
    if (r.exprs.size() < 2) {
        cx.out << "[extend] need 2 exprs: target, source\n";
        return;
    }
    auto tgt = r.exprs[0];
    auto src = r.exprs[1];
    cx.out << "[extend] " << (tgt.isString() ? tgt.asString() : "<expr>") << " with "
           << (src.isString() ? src.asString() : "<expr>") << "\n";
}

void execReverse(const sg::Rule& r, Context& cx) {
    auto name = getTargetListName(r, cx.out, "reverse");
    cx.out << "[reverse] " << name << "\n";
}

void execShuffle(const sg::Rule& r, Context& cx) {
    auto name = getTargetListName(r, cx.out, "shuffle");
    cx.out << "[shuffle] " << name << "\n";
}

void execSort(const sg::Rule& r, Context& cx) {
    auto name = getTargetListName(r, cx.out, "sort");
    auto it = r.attrs.find(sg::attr::Key);
    std::string key = (it != r.attrs.end() && it->second.isString()) ? it->second.asString() : "";
    cx.out << "[sort] " << name << (key.empty() ? "" : (" by " + key)) << "\n";
}

void execDeal(const sg::Rule& r, Context& cx) {
    cx.out << "[deal] (stub) n items to players from a list\n";
}

void execDiscard(const sg::Rule& r, Context& cx) {
    if (r.exprs.size() < 2) {
        cx.out << "[discard] need 2 exprs: count, target\n";
        return;
    }
    cx.out << "[discard] " << (r.exprs[0].isString() ? r.exprs[0].asString() : "<count>")
           << " from " << (r.exprs[1].isString() ? r.exprs[1].asString() : "<list>") << "\n";
}

}  // namespace interpreter::listops
