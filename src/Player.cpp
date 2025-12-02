#include "Player.hpp"
#include <algorithm> // for std::find_if, std::any_of

Player::Player(std::string name, int health) 
    : name_(std::move(name)), health_(health) {}

bool Player::isAlive() const { return health_ > 0; }

void Player::takeDamage(int amount) { health_ -= amount; }

void Player::heal(int amount) { health_ += amount; }

int Player::getHealth() const { return health_; }

void Player::addItem(std::shared_ptr<Item> item) {
    inventory_.push_back(item);
}

// using std::any_of to satisfy cppcheck
bool Player::hasItem(const std::string& itemName) const {
    return std::any_of(inventory_.begin(), inventory_.end(),
        [&](const std::shared_ptr<Item>& item) { return item->getName() == itemName; });
}

bool Player::removeItem(const std::string& itemName) {
    auto it = std::find_if(inventory_.begin(), inventory_.end(),
        [&](const std::shared_ptr<Item>& item) { return item->getName() == itemName; });
    
    if (it != inventory_.end()) {
        inventory_.erase(it);
        return true;
    }
    return false;
}

std::vector<std::shared_ptr<Item>> Player::getInventory() const {
    return inventory_;
}

void Player::setCurrentRoom(std::shared_ptr<Room> room) {
    currentRoom_ = room;
}

std::shared_ptr<Room> Player::getCurrentRoom() const {
    return currentRoom_;
}
