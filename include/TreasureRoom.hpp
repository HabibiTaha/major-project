#pragma once
#include "Room.hpp"
#include <string>
// A TreasureRoom may be locked and require a specific key item to enter
class TreasureRoom : public Room {
public:
    TreasureRoom(std::string id, std::string name, std::string description, std::string requiredKeyId = "");
    
    virtual std::string describe() const override;
    
    bool requiresKey() const;
    std::string getRequiredKeyName() const;
    bool isLocked() const;

    // Returns true if unlocking was successful
    bool unlock(const std::string &itemName);

private:
    std::string requiredKeyId_;
    bool locked_;
};
