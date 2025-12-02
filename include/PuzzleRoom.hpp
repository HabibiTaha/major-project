#pragma once
#include <string>
#include "Room.hpp"
//
class PuzzleRoom : public Room {
 public:
  PuzzleRoom(std::string id, std::string name, std::string desc,
             std::string hint, std::string answer);
 // Get hint for the puzzle
  std::string getHint() const;
  bool isSolved() const;
  bool tryAnswer(const std::string& answer);
  void onEnter(Player& player) override;

 private:
  std::string hint_;
  std::string answer_;
  bool solved_ = false;
};
