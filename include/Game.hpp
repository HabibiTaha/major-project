#pragma once
#include "World.hpp"
#include "Player.hpp"
#include <memory>
#include <string>
// The Game class manages the overall game state and main loop
class Game {
public:
    Game();
    void start(); 
    void run();   

private:
    void createWorld();
    void processCommand(const std::string& cmd, const std::string& arg);
    
    bool checkWin() const;
    bool checkLose() const;
    void printHelp() const;

    World world_;
    std::shared_ptr<Player> player_;
    
    int puzzlesSolved_ = 0;
    int turns_ = 0;
    const int MAX_TURNS = 70; // Limit number of turns
    bool escaped_ = false;    // Has the player escaped?
};
