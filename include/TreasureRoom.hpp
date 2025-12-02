#pragma once
#include <string>
#include "Room.hpp"
// TreasureRoom class representing a room that may be locked and requires a key
class TreasureRoom : public Room {
 public:
  TreasureRoom(std::string id, std::string name, std::string desc,
               std::string keyId = "");
// Describe the treasure room, indicating if it's locked
  std::string describe() const override;
// Check if the room requires a key
  bool requiresKey() const;
  std::string getRequiredKeyName() const;
  bool isLocked() const;
  bool unlock(const std::string &itemName);
// Unlock the room with the given item name
 private:
  std::string requiredKeyId_;
  bool locked_;
};
