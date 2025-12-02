#pragma once
#include <string>
#include "Room.hpp"
// Forward declaration
class DungeonRoom : public Room {
 public:
  DungeonRoom(std::string id, std::string name, std::string desc, int dmg = 10);
  int getDamage() const;
  void onEnter(Player& player) override;

 private:
  int damage_;
};
