#pragma once
#include <string>
#include "Room.hpp"
// TreasureRoom class representing a room that may be locked and requires a key to enter
class TreasureRoom : public Room {
 public:
  TreasureRoom(std::string id, std::string name, std::string desc,
               std::string keyId = "");

  virtual std::string describe() const override;
// Key management
  bool requiresKey() const;
  std::string getRequiredKeyName() const;
  bool isLocked() const;
  bool unlock(const std::string &itemName);
//
 private:
  std::string requiredKeyId_;
  bool locked_;
};
