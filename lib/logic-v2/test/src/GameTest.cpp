#include <gtest/gtest.h>

#include "Game/Game.h"
#include "Parser/Spec.h"

class GameTest : public ::testing::Test {
  protected:
    size_t gameID = 1;
    parser::Value hostName = parser::Value("HostPlayer");
    std::unique_ptr<game::Game> game;

    void SetUp() override {
        game = std::make_unique<game::Game>(gameID, hostName);
    }
};