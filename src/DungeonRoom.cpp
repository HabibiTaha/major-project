#include "DungeonRoom.hpp"
#include <iostream>
#include <utility>
#include "Player.hpp"
// DungeonRoom constructor
DungeonRoom::DungeonRoom(std::string id, std::string name,
                         std::string desc, int damage)
    : Room(std::move(id), std::move(name), std::move(desc)),
      damage_(damage) {}

int DungeonRoom::getDamage() const { return damage_; }
// When a player enters the dungeon room, they take damage
void DungeonRoom::onEnter(Player& player) {
  int dmg = damage_;
  if (!isLit()) {
    std::cout << "It is pitch black! You stumble blindly!\n";
    dmg *= 2;
  } // Double damage if the room is dar
  std::cout << ">>> TRAP ACTIVATED! You take " << dmg << " damage! <<<\n";
  player.takeDamage(dmg);
  std::cout << "Your health is now: " << player.getHealth() << "\n";
}
