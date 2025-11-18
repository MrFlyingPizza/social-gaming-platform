#pragma once
#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "Spec.h"
#include "Value.h"

namespace interpreter {

// Minimal player view for interpreter
// TODO: update with Existing player if possible?
struct Player {
    sg::Map data;
};

// Environment shared by executors
struct Environment {
    sg::Map constants;
    sg::Map variables;
    std::vector<Player> players;
    std::vector<sg::Map> audience;
    std::unordered_map<std::string, sg::Value> locals;  // loop vars, etc.
};

struct Context {
    Environment& env;
    std::ostream& out;

    // TODO: replace with real expression evaluator
    // Temporary, minimal resolver
    std::optional<sg::Value> tryResolve(const std::string& name) {
        if (auto it = env.locals.find(name); it != env.locals.end())
            return it->second;
        if (auto it = env.variables.find(name); it != env.variables.end())
            return it->second;
        if (auto it = env.constants.find(name); it != env.constants.end())
            return it->second;
        if (name == "players") {
            sg::List lst;
            lst.reserve(env.players.size());
            for (auto& p : env.players)
                lst.push_back(sg::Value{p.data});
            return sg::Value{lst};
        }
        return std::nullopt;
    }
};

}  // namespace interpreter
