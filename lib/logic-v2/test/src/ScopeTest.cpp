#include "gtest/gtest.h"

#include "Game/Scope.h"
#include "Game/Game.h"
#include "Interpreter/Interpreter.h"
#include "Parser/Value.h"

using namespace scope;
using namespace parser;

class ScopeTest : public ::testing::Test {
protected:
    size_t gameID = 1;
    std::unique_ptr<game::Game> game;

    void SetUp() override {
        // Use existing game file
        game = std::make_unique<game::Game>(gameID, "/workspaces/373-25-okroshka/games/werewolf.game", "HostPlayer");
    }

    void TearDown() override {
        
    }
};


// ========================================================================
// Scopes Adding/Getting/Updating Variables
//
// Note: For Running Rules, see MockScopeTest.cpp
// ========================================================================


// ============ TEST 1 ============
// Test creating a Scope and adding variables
TEST_F(ScopeTest, AddAndGetVariable) {
    Scope scope(*game, game->interpreter());

    double someValue = 42;
    Value val(someValue);
    scope.addVariable("x", val);

    Value retrieved = scope.getVariable("x");
    EXPECT_EQ(retrieved.asDouble(), 42);
}

// ============ TEST 2 ============
// Test updating variables
TEST_F(ScopeTest, UpdateVariable) {
    Scope scope(*game, game->interpreter());

    double someValue = 10;
    Value val(someValue);
    scope.addVariable("x", val);

    double someNewValue = 99;
    Value newVal(someNewValue);
    scope.updateVariable("x", newVal);

    Value retrieved = scope.getVariable("x");
    EXPECT_EQ(retrieved.asDouble(), 99);
}

// ============ TEST 3 ============
// Test nested scopes
TEST_F(ScopeTest, NestedScopes) {
    Scope scope(*game, game->interpreter());
    scope.addNestedScope("child");

    Scope* childScope = scope.getNestedScope("child");

    double someValue = 123;
    Value val(someValue);
    childScope->addVariable("y", val);

    EXPECT_EQ(childScope->getVariable("y").asDouble(), 123);
    EXPECT_EQ(scope.getNestedScope("child")->getVariable("y").asDouble(), 123);
}

