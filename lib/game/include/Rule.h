#pragma once
#include <variant>
#include <memory>
#include <optional>
#include <vector>

namespace rule {

    struct AllRules;

    template<typename Step>
    struct Rule {
        Step step;
        void run();
    };

    template<typename Step>
    void Rule<Step>::run() {
        step();
    }

}
