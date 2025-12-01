#pragma once
#include "Room.hpp"
// PuzzleRoom contains a puzzle that the player must solve to proceed
class PuzzleRoom : public Room {
public:
    PuzzleRoom(std::string id, std::string name, std::string description, std::string puzzleHint, std::string answer);
    
    std::string getHint() const;
    bool isSolved() const;
    
    // Returns true if the answer was correct
    bool tryAnswer(const std::string& answer);
    
    virtual void onEnter(Player& player) override;
private:
    std::string hint_;
    std::string answer_;
    bool solved_ = false;
};
