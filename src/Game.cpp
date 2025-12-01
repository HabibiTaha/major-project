#include "Game.hpp"
#include "TreasureRoom.hpp"
#include "PuzzleRoom.hpp"
#include "DungeonRoom.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <ctime> // For seeding random
// g++ -std=c++17 -I include src/*.cpp src/project/main.cpp -o game
// ./game
Game::Game() {
    // Seed random number generator for the NPC hints
    std::srand(std::time(nullptr));
    player_ = std::make_shared<Player>("Hero", 100);
}
// Initialize the game world and player starting position
void Game::start() {
    createWorld();
    auto startRoom = world_.getRoom("entrance_hall");
    if(startRoom) {
        player_->setCurrentRoom(startRoom);
    } else {
        std::cerr << "Error: Start room not found!\n";
    }
}