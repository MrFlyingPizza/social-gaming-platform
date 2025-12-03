#pragma once
#include <iostream>
#include <optional>
#include <queue>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

#include "Parser/Spec.h"
#include "Parser/Value.h"

namespace interpreter {

struct OutputEvent {
    std::string kind;
    int64_t target;
    std::string value;
};

struct ControlStructureEvent {
    // TODO
};

struct ListOperationEvent {
    // TODO
};

struct TimingEvent {
    // TODO
};

struct HumanInputEvent {
    // TODO
};

using OutboundEvent = std::variant<OutputEvent, ControlStructureEvent, ListOperationEvent,
                                   TimingEvent, HumanInputEvent>;

// Minimal player view for interpreter
struct Player {
    int64_t id;
    std::string name;
    parser::Map perPlayer;  // includes perPlayer fields
};

// Shared GameState snapshot that all rule structs can see.
// Each rule struct gets a reference to this via Context, so
// later they can do things like:
// - cx.env.variables["winners"] = ...
// - cx.env.locals["round"] = sg::Value{3}
struct Environment {
    parser::Map constants;
    parser::Map variables;
    std::vector<Player> players;
    std::vector<parser::Map> audience;
    std::unordered_map<std::string, parser::Value> locals;  // loop vars, etc.
};

// Context is passed to each rule's operator() to allow rules
// - read/write state via env (environment)
// - output via out (ostream)
struct Context {
    Environment& env;
    std::ostream& out;  // used for std::cout demo

    std::queue<OutboundEvent> outbound;

    int depth = 0;
    void indent() const {
        for (int i = 0; i < depth; ++i)
            out << "  ";  // 2 spaces per depth level
    }

    // TODO| may need to create a tryResolve or similar method
    // TODO| if needed to find a corresponding sg::Value. This
    // TODO| may be responsibility of expression evaluator
};

}  // namespace interpreter
