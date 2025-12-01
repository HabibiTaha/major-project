#include "DungeonRoom.hpp"
#include "Player.hpp"
#include <iostream>

DungeonRoom::DungeonRoom(std::string id, std::string name, std::string description, int damage)
: Room(std::move(id), std::move(name), std::move(description)), damage_(damage) {}
// Get the damage amount of the dungeon room
int DungeonRoom::getDamage() const { return damage_; }

void DungeonRoom::onEnter(Player& player) {
    int dmg = damage_;
    
    // If the room is dark, traps are harder to see
    if (!isLit()) {
        std::cout << "It is pitch black! You stumble blindly into the traps!\n";
        dmg *= 2; // Double damage
    }
    // Apply damage to player
    std::cout << ">>> TRAP ACTIVATED! You take " << dmg << " damage! <<<\n";
    player.takeDamage(dmg);
    std::cout << "Your health is now: " << player.getHealth() << "\n";
}
