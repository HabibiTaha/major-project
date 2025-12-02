#include "PuzzleRoom.hpp"
#include <iostream>
#include <utility>
// PuzzleRoom constructor
PuzzleRoom::PuzzleRoom(std::string id, std::string name, std::string desc,
                       std::string hint, std::string answer)
    : Room(std::move(id), std::move(name), std::move(desc)),
      hint_(std::move(hint)), answer_(std::move(answer)) {}
// Get the puzzle hint
std::string PuzzleRoom::getHint() const { return hint_; }
bool PuzzleRoom::isSolved() const { return solved_; }
// Try to answer the puzzle
bool PuzzleRoom::tryAnswer(const std::string& ans) {
  if (solved_) return true;
  if (ans == answer_) {
    solved_ = true;
    return true;
  }
  return false;
}
// When a player enters the puzzle room
void PuzzleRoom::onEnter(Player* player) { 
  if (!solved_) {
    std::cout << ">>> PUZZLE: " << hint_ << " <<<\n";// Show hint
    std::cout << "(Type 'answer <your guess>' to solve)\n";// Prompt
  }
}
