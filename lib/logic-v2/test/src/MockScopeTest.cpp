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

    MockScope(game::Game& game, interpreter::Interpreter& interp)
        : Scope(game, interp) {}

    MockScope(game::Game& game, Scope* parent, interpreter::Interpreter& interp)
        : Scope(game, parent, interp) {}

    void step() override {
        rulesRunCount++;

        for (Scope* child : getChildScopes()) {
            child->step();
        }

        setFinished(true);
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

// Test single scope
TEST_F(MockScopeTest, SingleScopeStepIncrementsCount) {
    MockScope s(*game, game->interpreter());

    s.step();

    EXPECT_EQ(s.rulesRunCount, 1);
}

// Test nested scopes
TEST_F(MockScopeTest, NestedScopesStepCountsAll) {
    MockScope parent(*game, game->interpreter());

    auto child1 = std::make_unique<MockScope>(*game, &parent, game->interpreter());
    auto child2 = std::make_unique<MockScope>(*game, &parent, game->interpreter());

    parent.getChildScopesMap().emplace("child1", std::move(child1));
    parent.getChildScopesMap().emplace("child2", std::move(child2));

    MockScope* c1 = dynamic_cast<MockScope*>(parent.getNestedScope("child1"));
    MockScope* c2 = dynamic_cast<MockScope*>(parent.getNestedScope("child2"));

    parent.step();

    EXPECT_EQ(parent.rulesRunCount, 1);
    EXPECT_EQ(c1->rulesRunCount, 1);
    EXPECT_EQ(c2->rulesRunCount, 1);
}
