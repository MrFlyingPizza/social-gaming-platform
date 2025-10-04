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

// Test adding a single client
TEST_F(LobbyTest, AddSingleClient) {
    Lobby lobby("lobby1");
    lobby.addClient(conn1);
    
    EXPECT_EQ(lobby.clients.size(), 1);
    EXPECT_EQ(lobby.clients[0], conn1);
}

// Test adding multiple clients
TEST_F(LobbyTest, AddMultipleClients) {
    Lobby lobby("lobby1");
    lobby.addClient(conn1);
    lobby.addClient(conn2);
    lobby.addClient(conn3);
    
    EXPECT_EQ(lobby.clients.size(), 3);
    EXPECT_EQ(lobby.clients[0], conn1);
    EXPECT_EQ(lobby.clients[1], conn2);
    EXPECT_EQ(lobby.clients[2], conn3);
}

// Test removing an existing client
TEST_F(LobbyTest, RemoveExistingClient) {
    Lobby lobby("lobby1");
    lobby.addClient(conn1);
    lobby.addClient(conn2);
    lobby.addClient(conn3);
    
    bool removed = lobby.removeClient(conn2);
    
    EXPECT_TRUE(removed);
    EXPECT_EQ(lobby.clients.size(), 2);
    EXPECT_EQ(lobby.clients[0], conn1);
    EXPECT_EQ(lobby.clients[1], conn3);
}

// Test removing a non-existing client
TEST_F(LobbyTest, RemoveNonExistingClient) {
    Lobby lobby("lobby1");
    lobby.addClient(conn1);
    
    Connection conn4{4};
    bool removed = lobby.removeClient(conn4);
    
    EXPECT_FALSE(removed);
    EXPECT_EQ(lobby.clients.size(), 1);
    EXPECT_EQ(lobby.clients[0], conn1);
}

// Test removing from an empty lobby
TEST_F(LobbyTest, RemoveFromEmptyLobby) {
    Lobby lobby("lobby1");
    
    bool removed = lobby.removeClient(conn1);
    
    EXPECT_FALSE(removed);
    EXPECT_TRUE(lobby.clients.empty());
}

