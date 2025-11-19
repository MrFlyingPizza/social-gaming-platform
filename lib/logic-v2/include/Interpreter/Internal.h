#pragma once
#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

// from parser
#include "Spec.h"
#include "Value.h"

namespace interpreter {

// TODO: update with Existing player if needed?
// Minimal player view for interpreter
struct Player {
    sg::Map data;
};

// Shared GameState snapshot that all rule structs can see.
// Each rule struct gets a reference to this via Context, so
// later they can do things like:
// - cx.env.variables["winners"] = ...
// - cx.env.locals["round"] = sg::Value{3}
struct Environment {
    sg::Map constants;
    sg::Map variables;
    std::vector<Player> players;
    std::vector<sg::Map> audience;
    std::unordered_map<std::string, sg::Value> locals;  // loop vars, etc.
};

// Context is passed to each rule's operator() to allow rules
// - read/write state via env (environment)
// - output via out (ostream)
struct Context {
    Environment& env;
    std::ostream& out;  // used for std::cout demo

    // current depth of rule execution, useful for debugging & indentation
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
