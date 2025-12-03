#include <cpp-tree-sitter.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Parser/Parse.h"
#include "Parser/Spec.h"
#include "TestHelpers.h"

namespace parser {

class ParseRulesTest : public BaseParseTest {
  protected:
    void SetUp() override {
        loadAndParseGameFile("/workspaces/373-25-okroshka/games/test/rules-coverage.game");
    }

    static const Value& getRequiredValue(const Map& valueMap, const std::string& key) {
        auto it = valueMap.find(key);
        if (it == valueMap.end()) {
            ADD_FAILURE() << "Missing key in map: " << key;
            throw std::runtime_error("Key not found: " + key);
        }
        return it->second;
    }

    static const Rule& getRule(const std::vector<Rule>& rules, size_t index) {
        if (index >= rules.size()) {
            ADD_FAILURE() << "Rule index " << index << " out of bounds (size: " << rules.size()
                          << ")";
            throw std::runtime_error("Rule index out of bounds");
        }
        return rules[index];
    }

    static const Value& getAttr(const Rule& rule, const std::string& key) {
        return getRequiredValue(rule.attrs, key);
    }
};

// ============================================================================
// Top-Level Rules
// ============================================================================

TEST_F(ParseRulesTest, TopLevelRulesStructure) {
    ASSERT_FALSE(spec.rules.empty()) << "Rules array should contain parsed rules";
    EXPECT_EQ(spec.rules.size(), 2)
        << "Expected 2 top-level rules: outer for loop and scores statement";
}

// ============================================================================
// Outer For Loop
// ============================================================================

TEST_F(ParseRulesTest, OuterForLoopStructureAndAttributes) {
    const auto& outer = getRule(spec.rules, 0);
    EXPECT_EQ(outer.kind, "for");
    EXPECT_EQ(outer.body.size(), 5)
        << "Outer loop should contain: discard, message, parallel_for, for, match";

    EXPECT_EQ(getAttr(outer, "var").asString(), "round");
    EXPECT_EQ(getAttr(outer, "iterable").asString(), "configuration.rounds.upfrom(1)");
}

// ============================================================================
// Discard Statement
// ============================================================================

TEST_F(ParseRulesTest, DiscardStatementStructureAndContent) {
    const auto& discard = getRule(spec.rules[0].body, 0);
    EXPECT_EQ(discard.kind, "discard");
    ASSERT_EQ(discard.exprs.size(), 2);
    EXPECT_EQ(discard.exprs[0].asString(), "winners.size()");
    EXPECT_EQ(discard.exprs[1].asString(), "winners");
}

// ============================================================================
// Message Statement
// ============================================================================

TEST_F(ParseRulesTest, MessageStatementStructureAndContent) {
    const auto& message = getRule(spec.rules[0].body, 1);
    EXPECT_EQ(message.kind, "message");
    ASSERT_EQ(message.exprs.size(), 2);
    EXPECT_EQ(message.exprs[0].asString(), "all");
    EXPECT_EQ(message.exprs[1].asString(), "Round {round}. Choose your weapon!");
}

// ============================================================================
// Parallel For Loop + Input
// ============================================================================

TEST_F(ParseRulesTest, ParallelForLoopStructureAndAttributes) {
    const auto& loop = getRule(spec.rules[0].body, 2);
    EXPECT_EQ(loop.kind, "parallel_for");
    EXPECT_EQ(loop.body.size(), 1) << "Parallel for should contain one input statement";
    EXPECT_EQ(getAttr(loop, "var").asString(), "player");
    EXPECT_EQ(getAttr(loop, "iterable").asString(), "players");
}

TEST_F(ParseRulesTest, InputStatementStructureAndAttributes) {
    const auto& input = getRule(spec.rules[0].body[2].body, 0);
    EXPECT_EQ(input.kind, "input");

    EXPECT_EQ(getAttr(input, "to").asString(), "player");
    ASSERT_TRUE(input.attrs.at("attrs").isMap());

    const auto& attrs = input.attrs.at("attrs").asMap();
    EXPECT_EQ(attrs.at("prompt").asString(), "{player.name}, choose your weapon!");
    EXPECT_EQ(attrs.at("choices").asString(), "weapons.name");
    EXPECT_EQ(attrs.at("target").asString(), "player.name");
    EXPECT_EQ(attrs.at("timeout").asInt(), 10);
}

// ============================================================================
// Weapon For Loop + Match + Extend
// ============================================================================

TEST_F(ParseRulesTest, WeaponForLoopStructureAndAttributes) {
    const auto& loop = getRule(spec.rules[0].body, 3);
    EXPECT_EQ(loop.kind, "for");
    EXPECT_EQ(loop.body.size(), 1) << "Weapon loop should contain one match statement";
    EXPECT_EQ(getAttr(loop, "var").asString(), "weapon");
    EXPECT_EQ(getAttr(loop, "iterable").asString(), "weapons");
}

TEST_F(ParseRulesTest, FirstMatchStructureAndCase) {
    const auto& match = getRule(spec.rules[0].body[3].body, 0);
    EXPECT_EQ(match.kind, "match");
    EXPECT_EQ(getAttr(match, "target").asString(),
              "!players.elements.weapon.contains(weapon.name)");
    EXPECT_EQ(match.body.size(), 1) << "First match should have one case";

    const auto& caseRule = getRule(match.body, 0);
    EXPECT_EQ(caseRule.kind, "case");
    EXPECT_TRUE(getAttr(caseRule, "pattern").asBool());
    EXPECT_EQ(caseRule.body.size(), 1) << "Case should contain one extend statement";

    const auto& extend = getRule(caseRule.body, 0);
    EXPECT_EQ(extend.kind, "extend");
    ASSERT_EQ(extend.exprs.size(), 2);
    EXPECT_EQ(extend.exprs[0].asString(), "winners");
    EXPECT_EQ(extend.exprs[1].asString(),
              "players.elements.collect(player, player.weapon = weapon.beats)");
}

// ============================================================================
// Second Match Statement (Tie + Winners)
// ============================================================================

TEST_F(ParseRulesTest, SecondMatchStatementStructure) {
    const auto& match = getRule(spec.rules[0].body, 4);
    EXPECT_EQ(match.kind, "match");
    EXPECT_EQ(getAttr(match, "target").asString(), "true");
    ASSERT_EQ(match.body.size(), 2)
        << "CRITICAL: Second match must have TWO cases (tie game and winners)";
}

TEST_F(ParseRulesTest, SecondMatchTieCaseStructureAndMessage) {
    const auto& match = getRule(spec.rules[0].body, 4);
    const auto& tieCase = getRule(match.body, 0);

    EXPECT_EQ(tieCase.kind, "case");
    std::string pattern = getAttr(tieCase, "pattern").asString();
    EXPECT_NE(pattern, "true") << "First case pattern should be complex OR expression";
    EXPECT_TRUE(pattern.find("winners.size()") != std::string::npos);
    EXPECT_TRUE(pattern.find("players.size()") != std::string::npos);
    EXPECT_TRUE(pattern.find("||") != std::string::npos);
    EXPECT_EQ(tieCase.body.size(), 1) << "Tie game case should have one message";

    const auto& msg = getRule(tieCase.body, 0);
    EXPECT_EQ(msg.kind, "message");
    ASSERT_EQ(msg.exprs.size(), 2);
    EXPECT_EQ(msg.exprs[0].asString(), "all");
    EXPECT_EQ(msg.exprs[1].asString(), "Tie game!");
}

TEST_F(ParseRulesTest, SecondMatchWinnerCaseStructureAndContent) {
    const auto& match = getRule(spec.rules[0].body, 4);
    const auto& winCase = getRule(match.body, 1);

    EXPECT_EQ(winCase.kind, "case");
    EXPECT_TRUE(getAttr(winCase, "pattern").asBool());
    EXPECT_EQ(winCase.body.size(), 2) << "Winners case should have message + for loop";

    const auto& msg = getRule(winCase.body, 0);
    EXPECT_EQ(msg.kind, "message");
    ASSERT_EQ(msg.exprs.size(), 2);
    EXPECT_EQ(msg.exprs[0].asString(), "all");
    EXPECT_EQ(msg.exprs[1].asString(), "Winners: {winners.elements.name}");

    const auto& loop = getRule(winCase.body, 1);
    EXPECT_EQ(loop.kind, "for");
    EXPECT_EQ(getAttr(loop, "var").asString(), "winner");
    EXPECT_EQ(getAttr(loop, "iterable").asString(), "winners");
    EXPECT_EQ(loop.body.size(), 1) << "Winner loop should contain one assignment";

    const auto& assign = getRule(loop.body, 0);
    EXPECT_EQ(assign.kind, "assign");
    EXPECT_EQ(getAttr(assign, "left").asString(), "winner.wins");
    EXPECT_EQ(getAttr(assign, "right").asString(), "winner.wins + 1");
}

// ============================================================================
// Scores Statement
// ============================================================================

TEST_F(ParseRulesTest, ScoresStatementStructureAndContent) {
    ASSERT_EQ(spec.rules.size(), 2);
    const auto& scores = getRule(spec.rules, 1);
    EXPECT_EQ(scores.kind, "scores");
    ASSERT_EQ(scores.exprs.size(), 1);
    ASSERT_TRUE(scores.exprs[0].isList());

    const auto& list = scores.exprs[0].asList();
    ASSERT_EQ(list.size(), 1);
    EXPECT_EQ(list[0].asString(), "wins");
}

// ============================================================================
// Edge Cases
// ============================================================================

TEST_F(ParseRulesTest, ComplexPatternNotTruncated) {
    const auto& match = getRule(spec.rules[0].body, 4);
    const auto& firstCase = getRule(match.body, 0);
    std::string pattern = getAttr(firstCase, "pattern").asString();

    EXPECT_TRUE(pattern.find("=") != std::string::npos) << "Pattern should contain equality";
    EXPECT_TRUE(pattern.find("||") != std::string::npos) << "Pattern should contain OR operator";
    EXPECT_GT(pattern.length(), 10) << "Complex pattern should not be truncated";
}

TEST_F(ParseRulesTest, NegationPreservedInMatchTarget) {
    const auto& match = getRule(spec.rules[0].body[3].body, 0);
    std::string target = getAttr(match, "target").asString();
    EXPECT_EQ(target.front(), '!') << "Negation operator should be preserved in match target";
}

}  // namespace parser