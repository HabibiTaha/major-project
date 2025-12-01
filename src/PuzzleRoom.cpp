#include "PuzzleRoom.hpp"
#include <iostream>
#include <algorithm>

PuzzleRoom::PuzzleRoom(std::string id, std::string name, std::string description, std::string puzzleHint, std::string answer)
: Room(std::move(id), std::move(name), std::move(description)), hint_(std::move(puzzleHint)), answer_(std::move(answer)) {}

std::string PuzzleRoom::getHint() const { return hint_; }
bool PuzzleRoom::isSolved() const { return solved_; }
// Check the player's answer against the puzzle answer
bool PuzzleRoom::tryAnswer(const std::string& ans) {
    if (solved_) return true; // Already solved
    if (ans == answer_) {
        solved_ = true;
        return true;
    }
    return false;
}
// When the player enters the room, show the puzzle hint if not solved
void PuzzleRoom::onEnter(Player& player) {
    if(!solved_) {
        std::cout << ">>> PUZZLE: " << hint_ << " <<<\n";
        std::cout << "(Type 'answer <your guess>' to solve)\n";
    }
}
