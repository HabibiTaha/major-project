#pragma once
#include <memory>
#include <string>
#include "Player.hpp"
#include "World.hpp"
// Game class managing the overall game state and flow
class Game {
 public:
  Game();
  void start();
  void run();

 private:
  void createWorld();
  void processCommand(const std::string& cmd, const std::string& arg);
// Check win/lose conditions
  bool checkWin() const;
  bool checkLose() const;
  void printHelp() const;
// Game state
  World world_;
  std::shared_ptr<Player> player_;

  int puzzlesSolved_ = 0;// Number of puzzles solved
  int turns_ = 0;// Number of turns taken
  const int MAX_TURNS = 70;// Maximum allowed turns
  bool escaped_ = false;// Has the player escaped
};

