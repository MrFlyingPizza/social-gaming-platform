// lib/logic/include/Spec.h
#pragma once

#include "Value.h"

namespace sg {

struct GameSpec {
    Map constants;    // e.g., { weapons: [ {...}, {...} ], colors: [...], ... }
    Map variables;    // e.g., { board: [], turn: 0, ... }
    Map perPlayer;    // defaults for each player (e.g., { score: 0 })
    Map perAudience;  // defaults for audience
                      //  TODO: add Config, Rules, etc., as model evolves
};

}  // namespace sg