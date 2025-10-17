// lib/logic/include/Spec.h
#pragma once

#include "Value.h"
#include <string>
#include <vector>

namespace sg {

struct Rule {
    std::string kind;         // short keyword (e.g., "for", "message", "match")
    std::string raw;          // raw source text for this statement
    Map attrs;                // keyed attributes (values use existing Value type)
    std::vector<Value> exprs; // Positional expressions used by many statements (e.g., exprs in message/discard/etc.)
    std::vector<Rule> body;   // Nested statements (body of blocks)
};

struct Config {
    std::string name;           // Game name
    Value playerRange;          // e.g., "1-6"
    Value audience;             // e.g., true/false
    Map setupRule;            // e.g., "each player starts with 5 cards"
};

struct GameSpec {
    Map constants;    // e.g., { weapons: [ {...}, {...} ], colors: [...], ... }
    Map variables;    // e.g., { board: [], turn: 0, ... }
    Map perPlayer;    // defaults for each player (e.g., { score: 0 })
    Map perAudience;  // defaults for audience
    std::vector<Rule> rules;

    Config config; 
};

}  // namespace sg