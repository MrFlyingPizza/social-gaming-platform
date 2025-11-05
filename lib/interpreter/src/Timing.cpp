#include "Timing.h"

#include "AttributeKeys.h"

// TODO: implement timing operations properly
namespace interpreter::timing {

void execTimer(const sg::Rule& r, Context& cx) {
    auto itDur = r.attrs.find(sg::attr::Duration);
    auto itMode = r.attrs.find(sg::attr::Mode);
    auto itFlag = r.attrs.find(sg::attr::FlagVar);
    cx.out << "[timer] duration=" << (itDur != r.attrs.end() ? itDur->second.asString() : "<expr>")
           << " mode=" << (itMode != r.attrs.end() ? itMode->second.asString() : "at most")
           << " flagvar=" << (itFlag != r.attrs.end() ? itFlag->second.asString() : "<none>")
           << " (body size=" << r.body.size() << ")\n";
}

}  // namespace interpreter::timing
