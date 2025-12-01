#pragma once
#include "Room.hpp"
// DungeonRoom is a room filled with traps that damage the player upon entry
class DungeonRoom : public Room {
public:
    DungeonRoom(std::string id, std::string name, std::string description, int damage = 10);
    int getDamage() const;
    
    // Override to hurt player
    virtual void onEnter(Player& player) override;
private:
    int damage_;
};
