#pragma once
#include "Room.hpp"

class DungeonRoom : public Room {
public:
    DungeonRoom(std::string id, std::string name, std::string description, int damage = 10);
    int getDamage() const;
    virtual void onEnter() override;
private:
    int damage_;
};
