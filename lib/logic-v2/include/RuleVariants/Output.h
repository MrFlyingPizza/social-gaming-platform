#pragma once

#include <iostream>
#include <algorithm>
#include "Interpreter/Internal.h"

// Each struct is a stateless executor for its rule kind.
namespace rules::output {

struct MessageRule {
    const parser::Rule* rule{nullptr};
    MessageRule() = default;
    explicit MessageRule(const parser::Rule* r) : rule(r) {}

    void operator()(Context& cx) const {
        if (!rule || rule->exprs.size() < 2) {
            cx.out << "MessageRule: invalid exprs\n";
            return;
        }

        const std::string targetExpr = rule->exprs[0].toString();
        const std::string messageExpr = rule->exprs[1].toString();

        std::string msg = messageExpr; // stubbed

        if (targetExpr == "all") {
            for (const auto& p : cx.env.players) {
                cx.outbound.push(
                    OutputEvent{
                        .kind   = "message",
                        .target = p.id,
                        .value  = msg
                    }
                );
            }
        } else {
            // Find the player
            auto it = std::find_if(
                cx.env.players.begin(),
                cx.env.players.end(),
                [&](const auto& p) { return p.name == targetExpr; }
            );

            if (it != cx.env.players.end()) {
                cx.outbound.push(
                    OutputEvent{
                        .kind   = "message",
                        .target = it->id,
                        .value  = msg
                    }
                );
            } else {
                cx.out << "MessageRule: target not found: " << targetExpr << "\n";
            }
        }
    }
};

struct ScoresRule {
    const parser::Rule* rule{nullptr};
    ScoresRule() = default;
    explicit ScoresRule(const parser::Rule* r) : rule(r) {}

    std::vector<std::string> keys;

    void operator()(Context& cx) const {
        for (const auto& player : cx.env.players) {
            for (const std::string& key : keys) {
                auto it = player.perPlayer.find(key);
                if (it != player.perPlayer.end()) {
                    cx.outbound.push(
                        OutputEvent{
                            .kind   = "score",
                            .target = player.id,
                            .value  = it->second.toString()
                        }
                    );
                }
            }
        }

        cx.out << "Queued scores for " << cx.env.players.size() << " players\n";
    }
};

}  // namespace rules::output
