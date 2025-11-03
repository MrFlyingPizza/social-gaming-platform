#pragma once
#include <variant>
#include <memory>
#include <optional>
#include <vector>
#include "Evaluator.h"

namespace game { class Game; } //forward declaration to break circular dependency

namespace rule {
    struct AllRules;

    template<typename Step>
    struct Rule {
        Step step;
        Rule(Step s) : step(std::move(s)) {}
        void run(game::Game& gameState, rule::Evaluator evaluator) {
            step(gameState, evaluator);
        }
    };
}
