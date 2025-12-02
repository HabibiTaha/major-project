#pragma once
#include <algorithm>
#include <memory>
#include <string>
#include <vector>
#include "Item.hpp"

class Room;
// Player class representing the player in the game
class Player {
 public:
  Player(std::string name, int health);

  bool isAlive() const;
  void takeDamage(int amount);
  void heal(int amount);
  int getHealth() const;
// Inventory management
  void addItem(std::shared_ptr<Item> item);
  bool hasItem(const std::string& itemName) const;
  bool removeItem(const std::string& itemName);
  std::vector<std::shared_ptr<Item>> getInventory() const;
// Current room management
  void setCurrentRoom(std::shared_ptr<Room> room);
  std::shared_ptr<Room> getCurrentRoom() const;

 private:
  std::string name_;
  int health_;
  std::vector<std::shared_ptr<Item>> inventory_;
  std::shared_ptr<Room> currentRoom_;
};
