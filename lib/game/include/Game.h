#include <cassert>
#include <cstdint>
#include <queue>

#include "Player.h"
#include "Value.h"

namespace game {
class Game {
  public:
    Game(const size_t& ID, const sg::Value& name);
    void addPlayer(const sg::Value& playerName);
    void removePlayer(const std::string& name);
    void endGame();

  private:
    std::unordered_map<std::string, sg::Map> listOfPlayers;
    // store host name in case its useful in the future (maybe when game is abandoned, so we know to
    // exit game?).
    std::string hostName;
    size_t gameID;
    std::queue<std::string> inbound, outbound;
};
}  // namespace game