#include "DungeonRoom.hpp"
// cppcheck-suppress missingIncludeSystem
#include <iostream>
// cppcheck-suppress missingIncludeSystem
#include <utility>
#include "Player.hpp"
// DungeonRoom constructor
DungeonRoom::DungeonRoom(std::string id, std::string name,
                         std::string desc, int damage)
    : Room(std::move(id), std::move(name), std::move(desc)),
      damage_(damage) {}
// Get the damage amount
int DungeonRoom::getDamage() const { return damage_; }
// When a player enters the dungeon room, apply damage
void DungeonRoom::onEnter(Player* player) {
  int dmg = damage_;
  if (!isLit()) {
    std::cout << "It is pitch black! You stumble blindly!\n";
    dmg *= 2;
  } // not lit
  std::cout << ">>> TRAP ACTIVATED! You take " << dmg << " damage! <<<\n";
  player->takeDamage(dmg); // Apply damage to player
  std::cout << "Your health is now: " << player->getHealth() << "\n";
}
