#pragma once
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include "Item.hpp"


class Room;

class Player {
public:
    Player(std::string name, int health);

    // Health / Life Status
    bool isAlive() const;
    void takeDamage(int amount);
    void heal(int amount);
    int getHealth() const;

    // Inventory
    void addItem(std::shared_ptr<Item> item);
    bool hasItem(const std::string& itemName) const;
    bool removeItem(const std::string& itemName);
    std::vector<std::shared_ptr<Item>> getInventory() const;

    // Movement
    void setCurrentRoom(std::shared_ptr<Room> room);
    std::shared_ptr<Room> getCurrentRoom() const;

private:
    std::string name_;
    int health_;
    std::vector<std::shared_ptr<Item>> inventory_;
    std::shared_ptr<Room> currentRoom_;
};
