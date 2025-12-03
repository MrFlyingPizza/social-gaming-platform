// lib/logic/include/Spec.h
#pragma once

#include <string>
#include <vector>

#include "Parser/ExpressionParser.h"
#include "Parser/Value.h"

namespace parser {

struct Rule {
    std::string kind;  // short keyword (e.g., "for", "message", "match")
    std::string raw;   // raw source text for this statement
    std::vector<Expression> flattenedExprList;
    Map attrs;                 // keyed attributes (values use existing Value type)
    std::vector<Value> exprs;  // Positional expressions used by many statements (e.g., exprs in
                               // message/discard/etc.)
    std::vector<Rule> body;    // Nested statements (body of blocks)
};

// Not using `Value` since we know top level config will always have specific types
struct Config {
    std::string name;                               // "Rock, Paper, Scissors"
    std::pair<int64_t, int64_t> playerRange{0, 0};  // (min, max)
    bool audience{false};                           // true / false
    Map setup;  // key -> Value::Map { kind, prompt, [range], [default], [choices] }
};

struct GameSpec {
    Map constants;    // e.g., { weapons: [ {...}, {...} ], colors: [...], ... }
    Map variables;    // e.g., { board: [], turn: 0, ... }
    Map perPlayer;    // defaults for each player (e.g., { score: 0 })
    Map perAudience;  // defaults for audience
    std::vector<Rule> rules;
    Config config;
};

}  // namespace parser