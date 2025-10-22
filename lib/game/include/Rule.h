#pragma once
#include <variant>
#include <memory>
#include <optional>
#include <vector>

namespace rule {

    struct ForRule;
    struct WhileRule;
    struct ParallelForRule;
    struct AllRules;

    template<typename Step>
    struct Rule {
        Step step;
        std::optional<std::vector<AllRules>> run();
    };

    struct AllRules : std::variant<
        std::unique_ptr<Rule<ForRule>>,
        std::unique_ptr<Rule<ParallelForRule>>,
        std::unique_ptr<Rule<WhileRule>>
    > {using variant::variant; };

    template<typename Step>
    std::optional<std::vector<AllRules>> Rule<Step>::run() {
        return step();
    }

}
