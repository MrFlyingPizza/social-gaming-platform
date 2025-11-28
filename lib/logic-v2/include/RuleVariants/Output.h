#pragma once

#include <iostream>
#include "Interpreter/Internal.h"

// Each struct is a stateless executor for its rule kind.
namespace rules::output {

struct MessageRule {
    const parser::Rule* rule{nullptr};
    MessageRule() = default;
    explicit MessageRule(const parser::Rule* r) : rule(r) {}

    void operator()(Context& cx) const {
        if (!rule || rule->exprs.empty()) {
            cx.out << "MessageRule: no expression\n";
            return;
        }

        // Extract target and message expression
        const std::string& targetExpr = rule->exprs[0];  // e.g., "all" or player name/id
        const std::string& messageExpr = rule->exprs[1]; // string stub

        std::string msg = messageExpr;

        if (targetExpr == "all") {
            // Send message to every player individually
            for (const auto& player : cx.env.players) {
				// Not sure how I'm supposed to access the outboundqueue from here
                game->enqueueOutbound({
                    .token  = "message",
                    .target = player.id,
                    .value  = msg
                });
            }
        } else {
            // Find the player
            auto it = std::find_if(
                cx.env.players.begin(),
                cx.env.players.end(),
                [&](const auto& p) { return p.name == targetExpr; }
            );

            if (it != cx.env.players.end()) {
                cx.game->enqueueOutbound({
                    .token  = "message",
                    .target = it->id,
                    .value  = msg
                });
            } else {
                cx.out << "MessageRule: target '" << targetExpr << "' not found\n";
            }
        }
    }
};

struct ScoresRule {
    const parser::Rule* rule{nullptr};
    ScoresRule() = default;
    explicit ScoresRule(const parser::Rule* r) : rule(r) {}

    void operator()(Context& cx) const {
        // Loop over all players
        for (const auto& player : cx.env.players) {
            // For each key in the rule (like "wins"), get the player's value
            std::ostringstream value;
            if (rule && !rule->exprs.empty()) {
                bool first = true;
                for (const auto& keyList : rule->exprs) {
                    if (!first) value << ",";
                    first = false;

                    const std::string& key = keyList;
                    auto it = player.perPlayer.find(key);
                    if (it != player.perPlayer.end()) {
                        value << it->second.toString();
                    } else {
                        value << "null";
                    }
                }
            }

            // Enqueue the outbound score event for this player
			// Not sure how I'm supposed to access the outboundqueue from here
            game->enqueueOutbound({
                .token  = "score",
                .target = player.id,
                .value  = value.str()
            });
        }
    }
};

}  // namespace rules::output
