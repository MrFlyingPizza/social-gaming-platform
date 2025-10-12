// lib/logic/include/Spec.h
#pragma once

#include "Value.h"

namespace sg {

struct GameSpec {
    Map constants;    // e.g., { weapons: [ {...}, {...} ], colors: [...], ... }
    Map variables;    // e.g., { board: [], turn: 0, ... }
    Map perPlayer;    // defaults for each player (e.g., { score: 0 })
    Map perAudience;  // defaults for audience
    struct Config {
        std::string name;           // Game name
        Value playerRange;          // e.g., "1-6"
        Value audience;             // e.g., true/false
        Value setupRule;            // e.g., "each player starts with 5 cards"
    } config;
};

}  // namespace sg