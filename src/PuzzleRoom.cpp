#include "PuzzleRoom.hpp"
#include <sstream>
#include <iostream>

PuzzleRoom::PuzzleRoom(std::string id, std::string name, std::string description, std::string puzzleHint)
: Room(std::move(id), std::move(name), std::move(description)), hint_(std::move(puzzleHint)), solved_(false) {}

std::string PuzzleRoom::getHint() const { return hint_; }
bool PuzzleRoom::isSolved() const { return solved_; }
void PuzzleRoom::solve() { solved_ = true; }

void PuzzleRoom::onEnter() {
    if(!solved_) {
        // Default behaviour: mention the puzzle.
        std::cout << "You sense a puzzle here. Hint: " << hint_ << std::endl;
    }
}
