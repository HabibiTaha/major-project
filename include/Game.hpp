#pragma once
#include <memory>
#include <string>
#include "Player.hpp"
#include "World.hpp"
// Game class managing the overall game flow
class Game {
 public:
  Game();
  void start();
  void run();
// Process player commands
 private:
  void createWorld();
  void processCommand(const std::string& cmd, const std::string& arg);

  bool checkWin() const;
  bool checkLose() const;
  void printHelp() const;

  World world_; 
  std::shared_ptr<Player> player_;// The player

  int puzzlesSolved_ = 0;// Number of puzzles solved
  int turns_ = 0;
  const int MAX_TURNS = 70;// Max turns before losing
  bool escaped_ = false;// Whether the player has escaped the dungeon
};
