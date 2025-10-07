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
    EXPECT_EQ(lobby.id, 0);
    EXPECT_EQ(lobby.name, "");
    EXPECT_TRUE(lobby.clients.empty());
    EXPECT_EQ(lobby.log, "");
}

// Test parameterized constructor
TEST_F(LobbyTest, ParameterizedConstructor) {
    Lobby lobby(1, "test-lobby");
    EXPECT_EQ(lobby.id, 1);
    EXPECT_EQ(lobby.name, "test-lobby");
    EXPECT_TRUE(lobby.clients.empty());
    EXPECT_EQ(lobby.log, "");
}

// Test getName function
TEST_F(LobbyTest, GetName) {
    Lobby lobby(5, "custom-lobby");
    EXPECT_EQ(lobby.getName(), "custom-lobby");
}

// Test adding a single client
TEST_F(LobbyTest, AddSingleClient) {
    Lobby lobby(1, "lobby1");
    lobby.addClient(conn1);
    
    EXPECT_EQ(lobby.clients.size(), 1);
    EXPECT_EQ(lobby.clients[0], conn1);
}

// Test adding multiple clients
TEST_F(LobbyTest, AddMultipleClients) {
    Lobby lobby(1, "lobby1");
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
    Lobby lobby(1, "lobby1");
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
    Lobby lobby(1, "lobby1");
    lobby.addClient(conn1);
    
    Connection conn4{4};
    bool removed = lobby.removeClient(conn4);
    
    EXPECT_FALSE(removed);
    EXPECT_EQ(lobby.clients.size(), 1);
    EXPECT_EQ(lobby.clients[0], conn1);
}

// Test removing from an empty lobby
TEST_F(LobbyTest, RemoveFromEmptyLobby) {
    Lobby lobby(1, "lobby1");
    
    bool removed = lobby.removeClient(conn1);
    
    EXPECT_FALSE(removed);
    EXPECT_TRUE(lobby.clients.empty());
}


// Test appending a single message
TEST_F(LobbyTest, AppendSingleMessage) {
    Lobby lobby(1, "lobby1");
    lobby.appendMessage("Hello, world!");
    
    EXPECT_EQ(lobby.log, "Hello, world!\n");
}

// Test appending multiple messages
TEST_F(LobbyTest, AppendMultipleMessages) {
    Lobby lobby(1, "lobby1");
    lobby.appendMessage("First message");
    lobby.appendMessage("Second message");
    lobby.appendMessage("Third message");
    
    std::string expected = "First message\nSecond message\nThird message\n";
    EXPECT_EQ(lobby.log, expected);
}

// Test appending empty message
TEST_F(LobbyTest, AppendEmptyMessage) {
    Lobby lobby(1, "lobby1");
    lobby.appendMessage("");
    
    EXPECT_EQ(lobby.log, "\n");
}

// Test clearing log
TEST_F(LobbyTest, ClearLog) {
    Lobby lobby(1, "lobby1");
    lobby.appendMessage("Message 1");
    lobby.appendMessage("Message 2");
    
    EXPECT_FALSE(lobby.log.empty());
    
    lobby.clearLog();
    
    EXPECT_TRUE(lobby.log.empty());
    EXPECT_EQ(lobby.log, "");
}

// Test clearing empty log
TEST_F(LobbyTest, ClearEmptyLog) {
    Lobby lobby(1, "lobby1");
    
    lobby.clearLog();
    
    EXPECT_TRUE(lobby.log.empty());
}

// Test append after clear
TEST_F(LobbyTest, AppendAfterClear) {
    Lobby lobby(1, "lobby1");
    lobby.appendMessage("Message 1");
    lobby.clearLog();
    lobby.appendMessage("Message 2");
    
    EXPECT_EQ(lobby.log, "Message 2\n");
}

// Test a combination of Lobby operations: add clients, append messages, remove clients
TEST_F(LobbyTest, ComplexWorkflow) {
    Lobby lobby(1, "game-lobby");
    
    // Add clients
    lobby.addClient(conn1);
    lobby.addClient(conn2);
    EXPECT_EQ(lobby.clients.size(), 2);
    
    // Append messages
    lobby.appendMessage("Player 1 joined");
    lobby.appendMessage("Player 2 joined");
    EXPECT_FALSE(lobby.log.empty());
    
    // Remove a client
    bool removed = lobby.removeClient(conn1);
    EXPECT_TRUE(removed);
    EXPECT_EQ(lobby.clients.size(), 1);
    
    // Append more messages
    lobby.appendMessage("Player 1 left");
    
    // Clear log
    lobby.clearLog();
    EXPECT_TRUE(lobby.log.empty());
    
    // Client list should remain unchanged
    EXPECT_EQ(lobby.clients.size(), 1);
    EXPECT_EQ(lobby.clients[0], conn2);
}
