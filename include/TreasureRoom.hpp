#pragma once
#include "Room.hpp"
#include <string>

class TreasureRoom : public Room {
public:
    TreasureRoom(std::string id, std::string name, std::string description, std::string requiredKeyId = "");
    virtual std::string describe() const override;
    bool requiresKey() const;
    std::string requiredKey() const;

    // attempt to unlock with item name; returns true if unlocked
    bool unlockWith(const std::string &itemName);

private:
    std::string requiredKeyId_;
};
