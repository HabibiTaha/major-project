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
// Create the game world with rooms, items, NPCs, and connections
void Game::createWorld() {
    // 1. Create Rooms
    auto r1 = std::make_shared<PuzzleRoom>("puzzle_entrance", "Puzzle Entrance", "A room with a musical riddle.", "What has keys but no locks?", "piano");
    auto r2 = std::make_shared<DungeonRoom>("dark_dungeon", "Dark Dungeon", "A damp place with spikes.", 15);
    auto r3 = std::make_shared<TreasureRoom>("treasure_vault", "Treasure Vault", "Gold everywhere!", "gold_key");
    auto r4 = std::make_shared<Room>("hallway_1", "Hallway 1", "A long hallway.");
    auto r5 = std::make_shared<Room>("hallway_2", "Hallway 2", "A narrow corridor.");
    auto r6 = std::make_shared<DungeonRoom>("pit_room", "Pit Room", "A deep pit.", 20);
    auto r7 = std::make_shared<PuzzleRoom>("library", "Library", "Books everywhere.", "What has words but never speaks?", "book");
    auto r8 = std::make_shared<Room>("armory", "Armory", "Weapons rack.");
    auto r9 = std::make_shared<TreasureRoom>("small_safe", "Small Safe", "A locked safe.", "silver_key");
    auto r10 = std::make_shared<Room>("garden", "Garden", "Overgrown plants.");
    auto r11 = std::make_shared<DungeonRoom>("spike_chamber", "Spike Chamber", "Clicking sounds...", 10);