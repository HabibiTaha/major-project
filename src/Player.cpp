#include "Player.hpp"
// cppcheck-suppress missingIncludeSystem
#include <algorithm>
// cppcheck-suppress missingIncludeSystem
#include <utility>
// Player constructor
Player::Player(std::string name, int health)
    : name_(std::move(name)), health_(health) {}
// Check if player is alive
bool Player::isAlive() const { return health_ > 0; }
// Reduce player's health by damage amount
void Player::takeDamage(int amount) { health_ -= amount; }
// Increase player's health by heal amount
void Player::heal(int amount) { health_ += amount; }
// Get current health
int Player::getHealth() const { return health_; }

void Player::addItem(std::shared_ptr<Item> item) {
  inventory_.push_back(item);
}
// Check if player has an item by name
bool Player::hasItem(const std::string& itemName) const {
  return std::any_of(inventory_.begin(), inventory_.end(),
      [&](const std::shared_ptr<Item>& item) {
        return item->getName() == itemName;
      });
}
// Remove item by name from inventory
bool Player::removeItem(const std::string& itemName) {
  auto it = std::find_if(inventory_.begin(), inventory_.end(),
      [&](const std::shared_ptr<Item>& item) {
        return item->getName() == itemName;
      });

  if (it != inventory_.end()) {
    inventory_.erase(it);
    return true;
  }
  return false;
}
// Get current inventory
std::vector<std::shared_ptr<Item>> Player::getInventory() const {
  return inventory_;
}
// Set current room
void Player::setCurrentRoom(std::shared_ptr<Room> room) {
  currentRoom_ = room;
}
// Get current room
std::shared_ptr<Room> Player::getCurrentRoom() const {
  return currentRoom_;
}
