#include "Lobby.h"
#include <gtest/gtest.h>

using namespace networking;

class LobbyTest : public ::testing::Test {
protected:
    void SetUp() override {
        conn1 = Connection{1};
        conn2 = Connection{2};
        conn3 = Connection{3};
    }

    Connection conn1;
    Connection conn2;
    Connection conn3;
};

// Test default constructor
TEST_F(LobbyTest, DefaultConstructor) {
    Lobby lobby;
    EXPECT_EQ(lobby.id, "");
    EXPECT_TRUE(lobby.clients.empty());
    EXPECT_EQ(lobby.log, "");
}

// Test parameterized constructor
TEST_F(LobbyTest, ParameterizedConstructor) {
    Lobby lobby("test-lobby");
    EXPECT_EQ(lobby.id, "test-lobby");
    EXPECT_TRUE(lobby.clients.empty());
    EXPECT_EQ(lobby.log, "");
}
