// src/project/main.cpp
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include <algorithm>
#include <cctype>

#include "World.hpp"
#include "TreasureRoom.hpp"
#include "PuzzleRoom.hpp"
#include "DungeonRoom.hpp"
#include "Item.hpp"
#include "NPC.hpp"

//run project: first paste g++ -std=c++17 -I include src/*.cpp src/project/*.cpp -o build/playGame.exe into terminal
//build project: after game runs, iput ./build/playGame.exe into terminal to play the game

static void print_help() {
    std::cout << "Commands:\n"
              << "  look              - describe current room\n"
              << "  exits             - list exit directions\n"
              << "  go <direction>    - move to another room\n"
              << "  enter             - trigger room onEnter()\n"
              << "  hint              - show puzzle hint (if any)\n"
              << "  take <item>       - pick up an item from the room\n"
              << "  use <item>        - use an item from your inventory\n"
              << "  read <item>       - read a readable item (e.g. ancient_tome)\n"
              << "  inventory         - list items you carry\n"
              << "  rooms             - list all room ids in world\n"
              << "  help              - show this help\n"
              << "  quit              - exit the game\n";
}

static inline std::string trim(const std::string &s) {
    size_t a = 0;
    while (a < s.size() && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    size_t b = s.size();
    while (b > a && std::isspace(static_cast<unsigned char>(s[b-1]))) --b;
    return s.substr(a, b - a);
}

// helper: check if inventory contains an item by name
static bool inventoryHas(const std::vector<std::shared_ptr<Item>>& inventory, const std::string &name) {
    return std::any_of(inventory.begin(), inventory.end(),
        [&](const std::shared_ptr<Item>& it){ return it && it->getName() == name; });
}

int main() {
    World world;

    // Create a variety of rooms (12 instances => satisfies 9-25)
    auto r1 = std::make_shared<PuzzleRoom>("puzzle_entrance", "Puzzle Entrance",
                                           "A room with an old riddle carved on the wall.",
                                           "solve_key_hint");
    auto r2 = std::make_shared<DungeonRoom>("dark_dungeon", "Dark Dungeon",
                                            "A damp dungeon with hidden traps.", 15);
    auto r3 = std::make_shared<TreasureRoom>("treasure_vault", "Treasure Vault",
                                             "Glittering treasure chests.", "gold_key");

    auto r4 = std::make_shared<Room>("hallway_1", "Hallway 1", "A long dimly lit hallway.");
    auto r5 = std::make_shared<Room>("hallway_2", "Hallway 2", "A narrow corridor with flickering lights.");
    auto r6 = std::make_shared<DungeonRoom>("pit_room", "Pit Room", "A room with a huge pit in the center.", 20);
    auto r7 = std::make_shared<PuzzleRoom>("library", "Library", "Old books line the walls.", "read the tome");
    auto r8 = std::make_shared<Room>("armory", "Armory", "Racks of rusty weapons.");
    auto r9 = std::make_shared<TreasureRoom>("small_safe", "Small Safe Room", "A small chamber with a locked safe.", "silver_key");
    auto r10 = std::make_shared<Room>("garden", "Overgrown Garden", "Weeds and vines have taken over.");
    auto r11 = std::make_shared<DungeonRoom>("spike_chamber", "Spike Chamber", "You hear faint clicking underfoot.", 10);
    auto r12 = std::make_shared<Room>("entrance_hall", "Entrance Hall", "The entry to the dungeon complex.");

    // Add rooms to world
    world.addRoom(r1); world.addRoom(r2); world.addRoom(r3); world.addRoom(r4);
    world.addRoom(r5); world.addRoom(r6); world.addRoom(r7); world.addRoom(r8);
    world.addRoom(r9); world.addRoom(r10); world.addRoom(r11); world.addRoom(r12);

    // Connect a network of rooms (simple graph)
    world.connectRooms("entrance_hall", "north", "hallway_1");
    world.connectRooms("hallway_1", "east", "hallway_2");
    world.connectRooms("hallway_2", "north", "dark_dungeon");
    world.connectRooms("dark_dungeon", "east", "treasure_vault");
    world.connectRooms("dark_dungeon", "south", "pit_room");
    world.connectRooms("pit_room", "west", "armory");
    world.connectRooms("armory", "north", "small_safe");
    world.connectRooms("hallway_1", "west", "library");
    world.connectRooms("library", "north", "garden");
    world.connectRooms("entrance_hall", "east", "spike_chamber");
    world.connectRooms("spike_chamber", "west", "entrance_hall");

    // Add items and NPCs
    r12->addItem(std::make_shared<Item>("torch", "A wooden torch. Can light a dark room."));
    r4->addItem(std::make_shared<Item>("silver_key", "A small tarnished silver key."));
    r5->addItem(std::make_shared<Item>("gold_key", "A heavy golden key with ornate teeth."));
    r7->addItem(std::make_shared<Item>("ancient_tome", "A dusty book with cryptic writing."));
    r8->addItem(std::make_shared<Item>("sword", "A rusty sword, still usable."));
    r2->addNPC(std::make_shared<NPC>("Goblin", "Grr... I guard this place."));
    r11->addNPC(std::make_shared<NPC>("Wasp", "Bzz... you are intruding."));

    // Some rooms start dark
    r2->setLit(false);
    r6->setLit(false);

    // Make spike_chamber require light and start dark (blocks east from entrance unless player has torch)
    r11->setRequiresLight(true);
    r11->setLit(false);

    // Starting room
    std::shared_ptr<Room> current = world.getRoom("entrance_hall");
    if (!current) {
        std::cerr << "Failed to find starting room.\n";
        return 1;
    }

    // player inventory
    std::vector<std::shared_ptr<Item>> inventory;

    std::cout << "Welcome! Type 'help' for commands.\n\n";
    std::cout << current->describe() << "\n";

    print_help();

    std::string line;
    while (true) {
        std::cout << "\n> ";
        if (!std::getline(std::cin, line)) break;
        line = trim(line);
        if (line.empty()) continue;

        std::string cmd;
        std::string arg;
        auto pos = line.find(' ');
        if (pos == std::string::npos) {
            cmd = line;
        } else {
            cmd = line.substr(0, pos);
            arg = trim(line.substr(pos + 1));
        }

        if (cmd == "quit" || cmd == "q") {
            std::cout << "Goodbye.\n";
            break;
        } else if (cmd == "help") {
            print_help();
        } else if (cmd == "look") {
            std::cout << current->describe() << "\n";
        } else if (cmd == "exits") {
            auto dirs = current->getExitDirections();
            if (dirs.empty()) {
                std::cout << "No exits.\n";
            } else {
                std::cout << "Exits: ";
                for (auto &d : dirs) std::cout << d << " ";
                std::cout << "\n";
            }
        } else if (cmd == "go") {
            if (arg.empty()) {
                std::cout << "Usage: go <direction>\n";
                continue;
            }
            auto next = current->getExit(arg);
            if (!next) {
                std::cout << "You can't go '" << arg << "' from here.\n";
            } else {
                // Block movement if destination requires light and is unlit and player does not have a torch
                if (next->requiresLight() && !next->isLit()) {
                    if (!inventoryHas(inventory, "torch")) {
                        std::cout << "It's too dark in that direction. You need a light source (try 'take torch' and 'use torch').\n";
                        continue;
                    }
                }

                current = next;
                std::cout << "You move " << arg << "...\n";
                std::cout << current->describe() << "\n";
                // automatically trigger onEnter
                current->onEnter();
            }
        } else if (cmd == "enter") {
            current->onEnter();
        } else if (cmd == "hint") {
            if (auto p = std::dynamic_pointer_cast<PuzzleRoom>(current)) {
                std::cout << "Puzzle hint: " << p->getHint() << "\n";
            } else {
                std::cout << "No puzzle here.\n";
            }
        } else if (cmd == "take") {
            if (arg.empty()) {
                std::cout << "Usage: take <item>\n";
                continue;
            }
            auto item = current->takeItem(arg);
            if (!item) {
                std::cout << "No such item '" << arg << "' here.\n";
            } else {
                std::cout << "You take the " << item->getName() << ".\n";
                inventory.push_back(item);
            }
        } else if (cmd == "inventory") {
            if (inventory.empty()) {
                std::cout << "You carry nothing.\n";
            } else {
                std::cout << "You carry:\n";
                for (auto &it : inventory) std::cout << "  " << it->getName() << " - " << it->getDescription() << "\n";
            }
        } else if (cmd == "use") {
            if (arg.empty()) {
                std::cout << "Usage: use <item>\n";
                continue;
            }
            // find item in inventory
            auto it = std::find_if(inventory.begin(), inventory.end(),
                [&](const std::shared_ptr<Item>& itmp){ return itmp->getName() == arg; });
            if(it == inventory.end()) {
                std::cout << "You don't have '" << arg << "'.\n";
                continue;
            }
            // Using a key on a TreasureRoom
            if (auto tr = std::dynamic_pointer_cast<TreasureRoom>(current)) {
                if (tr->requiresKey() && tr->unlockWith(arg)) {
                    std::cout << "You used " << arg << " to unlock the treasure!\n";
                    // optionally remove key from inventory
                    inventory.erase(it);
                    continue;
                }
            }
            // Using torch lights the room
            if (arg == "torch") {
                if (!current->isLit()) {
                    current->setLit(true);
                    std::cout << "You light the torch and the room brightens.\n";
                } else {
                    std::cout << "The room is already lit.\n";
                }
                continue;
            }
            std::cout << "Using " << arg << " did nothing notable here.\n";
        } else if (cmd == "read") {
            if (arg.empty()) {
                std::cout << "Usage: read <item>\n";
                continue;
            }
            // find item in inventory
            auto it = std::find_if(inventory.begin(), inventory.end(),
                [&](const std::shared_ptr<Item>& itmp){ return itmp->getName() == arg; });
            if(it == inventory.end()) {
                std::cout << "You don't have '" << arg << "'.\n";
                continue;
            }
            // SPECIAL CASE: reading the ancient tome
            if (arg == "ancient_tome") {
                std::cout << "You open the ancient tome...\n";
                std::cout << "The cryptic writing glows faintly. A hidden message reveals:\n";
                std::cout << "  'The path opens only to those who light the darkness.'\n";
                continue;
            }
            std::cout << "There is nothing interesting to read in '" << arg << "'.\n";
        } else if (cmd == "rooms") {
            auto ids = world.listRooms();
            std::cout << "Rooms in world:\n";
            for (auto &id : ids) std::cout << "  " << id << "\n";
        } else {
            std::cout << "Unknown command: " << cmd << "  (type 'help')\n";
        }
    }

    return 0;
}
