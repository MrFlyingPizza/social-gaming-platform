#include <gtest/gtest.h>

#include "Game.h"
#include "Spec.h"

class GameTest : public ::testing::Test {
  protected:
    size_t gameID = 1;
    sg::Value hostName = sg::Value("HostPlayer");
    std::unique_ptr<game::Game> game;

    void SetUp() override {
        game = std::make_unique<game::Game>(gameID, hostName);
    }
};