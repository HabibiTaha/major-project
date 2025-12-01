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
    auto r12 = std::make_shared<Room>("entrance_hall", "Entrance Hall", "The dungeon exit gate is here. It requires the MASTER KEY.");
    auto r13 = std::make_shared<PuzzleRoom>("sphinx_room", "Sphinx Room", "A sphinx blocks the way.", "What gets wetter the more it dries?", "towel");
    auto r14 = std::make_shared<PuzzleRoom>("alchemist_lab", "Alchemist Lab", "Bubbling potions everywhere.", "I can be cracked, made, told, and played. What am I?", "joke");
    auto r15 = std::make_shared<PuzzleRoom>("observatory", "Observatory", "A giant telescope points to the stars.", "What is the star in our solar system called?", "sun");

    // Add rooms
    world_.addRoom(r1); world_.addRoom(r2); world_.addRoom(r3); world_.addRoom(r4);
    world_.addRoom(r5); world_.addRoom(r6); world_.addRoom(r7); world_.addRoom(r8);
    world_.addRoom(r9); world_.addRoom(r10); world_.addRoom(r11); world_.addRoom(r12);
    world_.addRoom(r13); world_.addRoom(r14); world_.addRoom(r15);

    // 2. Connect Rooms
    world_.connectRooms("entrance_hall", "north", "hallway_1");
    world_.connectRooms("hallway_1", "south", "entrance_hall");

    world_.connectRooms("entrance_hall", "south", "puzzle_entrance");
    world_.connectRooms("puzzle_entrance", "north", "entrance_hall");

    world_.connectRooms("entrance_hall", "east", "spike_chamber");
    world_.connectRooms("spike_chamber", "west", "entrance_hall");

    world_.connectRooms("hallway_1", "east", "hallway_2");
    world_.connectRooms("hallway_2", "west", "hallway_1");

    world_.connectRooms("hallway_1", "west", "library");
    world_.connectRooms("library", "east", "hallway_1");

    world_.connectRooms("hallway_2", "north", "dark_dungeon");
    world_.connectRooms("dark_dungeon", "south", "hallway_2");

    world_.connectRooms("dark_dungeon", "east", "treasure_vault");
    world_.connectRooms("treasure_vault", "west", "dark_dungeon");

    world_.connectRooms("dark_dungeon", "west", "pit_room");
    world_.connectRooms("pit_room", "east", "dark_dungeon");

    world_.connectRooms("pit_room", "west", "armory");
    world_.connectRooms("armory", "east", "pit_room");

    world_.connectRooms("armory", "north", "small_safe");
    world_.connectRooms("small_safe", "south", "armory");

    world_.connectRooms("library", "north", "garden");
    world_.connectRooms("garden", "south", "library");

    world_.connectRooms("library", "west", "alchemist_lab");
    world_.connectRooms("alchemist_lab", "east", "library");

    world_.connectRooms("garden", "north", "sphinx_room");
    world_.connectRooms("sphinx_room", "south", "garden");

    world_.connectRooms("garden", "east", "observatory");
    world_.connectRooms("observatory", "west", "garden");

    // 3. Items & NPCs
    r12->addItem(std::make_shared<Item>("torch", "A wooden torch."));
    r4->addItem(std::make_shared<Item>("silver_key", "A small silver key."));
    r5->addItem(std::make_shared<Item>("gold_key", "A heavy gold key."));
    r8->addItem(std::make_shared<Item>("sword", "A rusty sword."));
    
    // Existing Goblin
    r2->addNPC(std::make_shared<NPC>("Goblin", "I guard the gold!"));

    // Guide NPC
    r12->addNPC(std::make_shared<NPC>("Guide", 
        "Welcome, traveler. I can help you, but first you must prove your wit.",
        "I fly without wings. I cry without eyes. What am I?", 
        "cloud"
    ));
    
    r2->setLit(false); 
}
// Main game loop
void Game::run() {
    std::cout << R"(
  _________________________________________________________
 /                                                         \
|   THE PAKIMALI DUNGEON ADVENTURE                          |
|                                                           |
|   > Solve 5 Puzzles to find the MASTER KEY                |
|   > Escape through the ENTRANCE HALL Gate                 |
|   > Talk to the GUIDE for a free hint!                    |
|   > Use items to unlock TREASURE ROOMS                    |
|   > Beware of the 70 turn limit! run out and you're done  |
 \_________________________________________________________/
)" << "\n";
    // Show help at start
    printHelp();
    std::cout << "=================================================================\n\n";
    std::cout << player_->getCurrentRoom()->describe() << "\n";
    // Trigger onEnter for starting room
    std::string line;
    while(player_->isAlive() && !checkWin() && !checkLose()) {
        std::cout << "\n(" << turns_ << "/" << MAX_TURNS << ") > ";
        if (!std::getline(std::cin, line)) break;
        
        std::string cmd, arg;
        auto pos = line.find(' ');
        if (pos == std::string::npos) cmd = line;
        else {
            cmd = line.substr(0, pos);
            arg = line.substr(pos+1);
            arg.erase(0, arg.find_first_not_of(" \t"));
            arg.erase(arg.find_last_not_of(" \t") + 1);
        }

        if(cmd == "quit" || cmd == "q") break;
        processCommand(cmd, arg);
        turns_++;
    }

    if(checkWin()) std::cout << "\n*** CONGRATULATIONS! YOU UNLOCKED THE GATE AND ESCAPED! ***\n";
    else if(!player_->isAlive()) std::cout << "\n*** GAME OVER: YOU DIED ***\n";
    else if(checkLose()) std::cout << "\n*** GAME OVER: TIME RAN OUT ***\n";
}
// Check win/lose conditions
bool Game::checkWin() const { return escaped_; }
bool Game::checkLose() const { return turns_ >= MAX_TURNS; }
// Print available commands
void Game::printHelp() const {
    std::cout << "COMMANDS:\n";
    std::cout << "  go <dir>        : Move (north, south, east, west)\n";
    std::cout << "  look            : Describe the current room\n";
    std::cout << "  take <item>     : Pick up an item\n";
    std::cout << "  use <item>      : Use an item (unlock doors, escape)\n";
    std::cout << "  inventory       : List your items\n";
    std::cout << "  talk <npc>      : Speak to a character (e.g. 'talk guide')\n";
    std::cout << "  answer <word>   : Solve a puzzle (e.g. 'answer piano')\n";
    std::cout << "  cheats          : Show all puzzle answers (SPOILERS!)\n";
    std::cout << "  quit            : Exit\n";
}
// Process player commands
void Game::processCommand(const std::string& cmd, const std::string& arg) {
    auto currentRoom = player_->getCurrentRoom();
// Cheat command to show all puzzle answers
    if(cmd == "help") printHelp();
    else if(cmd == "look") std::cout << currentRoom->describe() << "\n";
    else if(cmd == "inventory") {
        auto inv = player_->getInventory();
        if(inv.empty()) std::cout << "You carry nothing.\n";
        else for(auto &i : inv) std::cout << "- " << i->getName() << ": " << i->getDescription() << "\n";
    } 
    else if(cmd == "go") {
        if(arg.empty()) { std::cout << "Go where?\n"; return; }
        auto next = currentRoom->getExit(arg);
        if(next) {
            if (auto tr = std::dynamic_pointer_cast<TreasureRoom>(next)) {
                if(tr->isLocked()) {
                    std::cout << "The door is locked! It has a keyhole for: " << tr->getRequiredKeyName() << "\n";
                    std::cout << "(Hint: Stand here and type 'use " << tr->getRequiredKeyName() << "')\n";
                    return; 
                }
            }
            player_->setCurrentRoom(next);
            std::cout << "You move " << arg << "...\n";
            std::cout << next->describe() << "\n";
            next->onEnter(*player_); 
        } else {
            std::cout << "You can't go that way.\n";
        }
    }
    else if(cmd == "take") {
        auto item = currentRoom->takeItem(arg);
        if(item) {
            player_->addItem(item);
            std::cout << "Taken.\n";
        } else std::cout << "Not here.\n";
    }
    else if(cmd == "talk") {
        auto npcs = currentRoom->getNPCs();
        bool found = false;
        for(auto& npc : npcs) {
            if(arg.empty() || npc->getName() == arg || arg == "npc" || arg == "guide") {
                std::cout << npc->getName() << " says:\n\"" << npc->talk() << "\"\n";
                if(npc->hasRiddle() && !npc->isSolved()) {
                    std::cout << "(Hint: Type 'answer <word>' to solve the riddle!)\n";
                }
                found = true;
                break;
            }
        }
        if(!found) std::cout << "There is no one here by that name to talk to.\n";
    }
    else if(cmd == "answer") {
        bool handled = false;

        // 1. Check Room Puzzle
        auto pRoom = std::dynamic_pointer_cast<PuzzleRoom>(currentRoom);
        if(pRoom) {
            if(pRoom->isSolved()) {
                std::cout << "You already solved this room's puzzle.\n";
                handled = true;
            } else {
                bool correct = pRoom->tryAnswer(arg);
                if(correct) {
                    std::cout << "Correct! The room's magic fades.\n";
                    puzzlesSolved_++;
                    std::cout << "Puzzles solved: " << puzzlesSolved_ << "/5\n";
                    if(puzzlesSolved_ == 5) {
                        std::cout << "\n*** CLANK! ***\n";
                        std::cout << "A heavy, glowing MASTER_KEY falls from the ceiling!\n";
                        std::cout << "Go to the ENTRANCE HALL and use it to escape!\n";
                        player_->addItem(std::make_shared<Item>("master_key", "The key to the exit gate."));
                    }
                } else { // kills if player answers sphinx wrong
                    std::cout << "Wrong answer.\n";
                    if(currentRoom->getId() == "sphinx_room") {
                        std::cout << "The Sphinx roars: 'WRONG ANSWER! NOW YOU ARE DINNER!'\n";
                        std::cout << "The Sphinx pounces and devours you instantly.\n";
                        player_->takeDamage(9999); 
                    } else {
                        std::cout << "Try again.\n";
                    }
                }
                handled = true;
            }
        }

        // 2. Check NPC Riddle
        if(!handled) {
            auto npcs = currentRoom->getNPCs();
            for(auto& npc : npcs) {
                if(npc->hasRiddle() && !npc->isSolved()) {
                    if(npc->tryAnswer(arg)) {
                        std::cout << "The " << npc->getName() << " smiles.\n";
                        std::cout << "\"Correct! Here is a secret hint: " << npc->getRandomHint() << "\"\n";
                        handled = true;
                    } else {
                        std::cout << npc->getName() << " says: \"That is incorrect.\"\n";
                        handled = true;
                    }
                }
            }
        }

        if(!handled) std::cout << "There is no riddle to answer here.\n";
    }
    else if(cmd == "use") {
        if(!player_->hasItem(arg)) { std::cout << "You don't have that.\n"; return; }
        
        if(arg == "master_key" && currentRoom->getId() == "entrance_hall") {
            std::cout << "You insert the Master Key into the heavy iron gate...\n";
            std::cout << "CLICK. The gate opens to the outside world!\n";
            escaped_ = true;
            return;
        }
// Try to use item on adjacent TreasureRoom locks
        bool used = false;
        auto dirs = currentRoom->getExitDirections();
        for(const auto& dir : dirs) {
            auto neighbor = currentRoom->getExit(dir);
            if(auto tr = std::dynamic_pointer_cast<TreasureRoom>(neighbor)) {
                if(tr->isLocked() && tr->getRequiredKeyName() == arg) {
                    tr->unlock(arg);
                    std::cout << "You turn the " << arg << " in the door to the " << dir << ".\n";
                    std::cout << "CLICK! The door is unlocked.\n";
                    used = true;
                    break;
                }
            }
        }
// Generic item use (e.g., torch to light room)
        if(!used) {
            if(arg == "torch") {
                currentRoom->setLit(true);
                std::cout << "You light the torch.\n";
            } else {
                std::cout << "You used " << arg << ", but nothing happened here.\n";
            }
        }
    } 
    else if(cmd == "cheats") {
        std::cout << "--- SPOILER: PUZZLE ANSWERS ---\n";
        std::cout << "1. Puzzle Entrance : piano\n";
        std::cout << "2. Library         : book\n";
        std::cout << "3. Alchemist Lab   : joke\n";
        std::cout << "4. Sphinx Room     : towel\n";
        std::cout << "5. Observatory     : sun\n";
        std::cout << "6. Guide NPC       : cloud\n";
        std::cout << "-------------------------------\n";
    }
    else {
        std::cout << "Unknown command.\n";
    }
}

