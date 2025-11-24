#pragma once
#include "Room.hpp"
#include <string>

class PuzzleRoom : public Room {
public:
    PuzzleRoom(std::string id, std::string name, std::string description, std::string puzzleHint);
    std::string getHint() const;
    bool isSolved() const;
    void solve();
    virtual void onEnter() override;
private:
    std::string hint_;
    bool solved_ = false;
};
