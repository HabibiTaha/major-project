#include "DungeonRoom.hpp"
#include <iostream>

DungeonRoom::DungeonRoom(std::string id, std::string name, std::string description, int damage)
: Room(std::move(id), std::move(name), std::move(description)), damage_(damage) {}

int DungeonRoom::getDamage() const { return damage_; }

void DungeonRoom::onEnter() {
    // Example effect: print damage message -- game logic should apply damage to player.
    std::cout << "You feel a trap trigger! This room can deal " << damage_ << " damage." << std::endl;
}
