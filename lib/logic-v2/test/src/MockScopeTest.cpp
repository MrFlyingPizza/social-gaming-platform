#include "gtest/gtest.h"
#include "Game/Scope.h"
#include "Game/Game.h"
#include "Interpreter/Interpreter.h"
#include "Parser/Value.h"

using namespace scope;
using namespace parser;

class MockScope : public Scope {
public:
    int rulesRunCount = 0;
    int numberOfTestRules = 0;

    MockScope(game::Game& game, interpreter::Interpreter& interp)
        : Scope(game, interp) {}

    MockScope(game::Game& game, Scope* parent, interpreter::Interpreter& interp)
        : Scope(game, parent, interp) {}

    void step() override {
        if (isFinished()) return;

        bool allChildrenFinished = true;
        for (Scope* child : getChildScopes()) {
            child->step();
            if (!child->isFinished()) {
                allChildrenFinished = false;
            }
        }

        if (!allChildrenFinished) return;

        if (numberOfTestRules > 0) {
            rulesRunCount++;
            numberOfTestRules--;
        }

        if (numberOfTestRules == 0) {
            setFinished(true);
        }
    }

    void setNumberOfTestRules(int count) {
        numberOfTestRules = count;
    }

protected:
    // Helper to access child scopes safely
    std::vector<Scope*> getChildScopes() {
        std::vector<Scope*> children;
        for (auto& [name, childPtr] : getChildScopesMap()) {
            children.push_back(childPtr.get());
        }
        return children;
    }

};

// Test fixture
class MockScopeTest : public ::testing::Test {
protected:
    std::unique_ptr<game::Game> game;

    void SetUp() override {
        game = std::make_unique<game::Game>(
            1, "/workspaces/373-25-okroshka/games/werewolf.game", "HostPlayer"
        );
    }
};

// Helper: repeatedly step until finished (for readability)
static void runToCompletion(Scope& s) {
    while (!s.isFinished()) {
        s.step();
    }
}



// ========================================================================
// MockScopes Running Rules
// ========================================================================


// ============ TEST 0 ============
// Test single scope
TEST_F(MockScopeTest, SingleScopeStepIncrementsCount) {
    MockScope scope(*game, game->interpreter());
    scope.setNumberOfTestRules(1);

    scope.step();

    EXPECT_EQ(scope.rulesRunCount, 1);
    EXPECT_EQ(scope.numberOfTestRules, 0);
    EXPECT_EQ(scope.isFinished(), true);
}


// ============ TEST 1 ============
// Only one scope, has X rules, runs until finished.
TEST_F(MockScopeTest, SingleScopeRunsAllRules) {
    MockScope scope(*game, game->interpreter());
    scope.setNumberOfTestRules(5);

    runToCompletion(scope);

    EXPECT_TRUE(scope.isFinished());
    EXPECT_EQ(scope.rulesRunCount, 5);
}


// ============ TEST 2 ============
// Parent has 0 rules, child has X rules → ensure child finishes.
TEST_F(MockScopeTest, ParentEmptyChildRunsRules) {
    MockScope parent(*game, game->interpreter());
    parent.setNumberOfTestRules(0);

    // Create a single child with 3 rules
    auto child = std::make_unique<MockScope>(*game, &parent, game->interpreter());
    child->setNumberOfTestRules(3);

    MockScope* childPtr = child.get();

    // Insert into parent's child map
    parent.getChildScopesMap().emplace("child", std::move(child));

    // Run until all scopes finish
    runToCompletion(parent);

    // Assertions
    EXPECT_TRUE(childPtr->isFinished());
    EXPECT_TRUE(parent.isFinished());

    EXPECT_EQ(childPtr->rulesRunCount, 3);
    EXPECT_EQ(parent.rulesRunCount, 0);
}


// ============ TEST 3 ============
// Parent with two children, each child has different numbers of rules.
TEST_F(MockScopeTest, TwoChildrenWithDifferentRuleCounts) {
    MockScope parent(*game, game->interpreter());
    parent.setNumberOfTestRules(0);

    auto childA = std::make_unique<MockScope>(*game, &parent, game->interpreter());
    auto childB = std::make_unique<MockScope>(*game, &parent, game->interpreter());

    MockScope* a = childA.get();
    MockScope* b = childB.get();

    parent.getChildScopesMap().emplace("childA", std::move(childA));
    parent.getChildScopesMap().emplace("childB", std::move(childB));

    a->setNumberOfTestRules(2);
    b->setNumberOfTestRules(5);

    runToCompletion(parent);

    EXPECT_TRUE(a->isFinished());
    EXPECT_TRUE(b->isFinished());
    EXPECT_TRUE(parent.isFinished());
    EXPECT_EQ(a->rulesRunCount, 2);
    EXPECT_EQ(b->rulesRunCount, 5);
}


// ============ TEST 4 ============
// 5 scopes:
// - parent
//   - child 1
//     - child 1a
//   - child 2
//     - child 2a
// bottom-level children have X rules; others have 0.
TEST_F(MockScopeTest, FiveScopeThreeLevelTreeBottomOnlyHasRules) {
    MockScope parent(*game, game->interpreter());
    parent.setNumberOfTestRules(0);

    // LEVEL 1: children c1, c2
    auto c1Ptr = std::make_unique<MockScope>(*game, &parent, game->interpreter());
    auto c2Ptr = std::make_unique<MockScope>(*game, &parent, game->interpreter());

    MockScope* c1 = c1Ptr.get();
    MockScope* c2 = c2Ptr.get();

    parent.getChildScopesMap().emplace("c1", std::move(c1Ptr));
    parent.getChildScopesMap().emplace("c2", std::move(c2Ptr));

    c1->setNumberOfTestRules(0);
    c2->setNumberOfTestRules(0);

    // LEVEL 2: children c1a, c2a
    auto c1aPtr = std::make_unique<MockScope>(*game, c1, game->interpreter());
    auto c2aPtr = std::make_unique<MockScope>(*game, c2, game->interpreter());

    MockScope* c1a = c1aPtr.get();
    MockScope* c2a = c2aPtr.get();

    c1->getChildScopesMap().emplace("c1a", std::move(c1aPtr));
    c2->getChildScopesMap().emplace("c2a", std::move(c2aPtr));

    c1a->setNumberOfTestRules(3);
    c2a->setNumberOfTestRules(4);

    runToCompletion(parent);

    EXPECT_TRUE(parent.isFinished());
    EXPECT_TRUE(c1->isFinished());
    EXPECT_TRUE(c2->isFinished());
    EXPECT_TRUE(c1a->isFinished());
    EXPECT_TRUE(c2a->isFinished());

    EXPECT_EQ(c1a->rulesRunCount, 3);
    EXPECT_EQ(c2a->rulesRunCount, 4);
}


// ============ TEST 5 ============
// Same structure as 4, but ALL scopes have rule counts.
TEST_F(MockScopeTest, FiveScopeTreeAllHaveRules) {
    MockScope parent(*game, game->interpreter());
    parent.setNumberOfTestRules(1);

    // LEVEL 1: c1, c2
    auto c1Ptr = std::make_unique<MockScope>(*game, &parent, game->interpreter());
    auto c2Ptr = std::make_unique<MockScope>(*game, &parent, game->interpreter());

    MockScope* c1 = c1Ptr.get();
    MockScope* c2 = c2Ptr.get();

    parent.getChildScopesMap().emplace("c1", std::move(c1Ptr));
    parent.getChildScopesMap().emplace("c2", std::move(c2Ptr));

    c1->setNumberOfTestRules(2);
    c2->setNumberOfTestRules(3);

    // LEVEL 2: c1a, c2a
    auto c1aPtr = std::make_unique<MockScope>(*game, c1, game->interpreter());
    auto c2aPtr = std::make_unique<MockScope>(*game, c2, game->interpreter());

    MockScope* c1a = c1aPtr.get();
    MockScope* c2a = c2aPtr.get();

    c1->getChildScopesMap().emplace("c1a", std::move(c1aPtr));
    c2->getChildScopesMap().emplace("c2a", std::move(c2aPtr));

    c1a->setNumberOfTestRules(4);
    c2a->setNumberOfTestRules(1);

    runToCompletion(parent);

    EXPECT_TRUE(parent.isFinished());
    EXPECT_TRUE(c1->isFinished());
    EXPECT_TRUE(c2->isFinished());
    EXPECT_TRUE(c1a->isFinished());
    EXPECT_TRUE(c2a->isFinished());

    EXPECT_EQ(parent.rulesRunCount, 1);
    EXPECT_EQ(c1->rulesRunCount, 2);
    EXPECT_EQ(c2->rulesRunCount, 3);
    EXPECT_EQ(c1a->rulesRunCount, 4);
    EXPECT_EQ(c2a->rulesRunCount, 1);
}

