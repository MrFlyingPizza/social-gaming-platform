#pragma once
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

#include "Internal.h"
#include "RuleKind.h"
#include "Spec.h"
#include "Value.h"

// TODO: this entire file and associated .cpp needs to be updated to reflect visitor pattern
namespace interpreter {

struct ProgItem {
    const sg::Rule& rule;
    RuleKind kind;
};

class Interpreter {
  public:
    explicit Interpreter(const sg::GameSpec& spec, std::ostream& out = std::cout);

    void load();  // stage top-level rules
    void run();   // run all (blocking)

    Environment& env();

  private:
    const sg::GameSpec& spec_;
    Environment env_;
    std::ostream& out_;
    std::vector<ProgItem> program_;  // stack-like program

    void dispatch(const ProgItem& item, Context& cx);
    static void pushBodyFront(std::vector<ProgItem>& prog, const std::vector<sg::Rule>& body);
};

}  // namespace interpreter
