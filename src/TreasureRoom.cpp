#include "TreasureRoom.hpp"
// cppcheck-suppress missingIncludeSystem
#include <sstream>
// cppcheck-suppress missingIncludeSystem
#include <utility>
// TreasureRoom constructor
TreasureRoom::TreasureRoom(std::string id, std::string name, std::string desc,
                           std::string keyId)
    : Room(std::move(id), std::move(name), std::move(desc)),
      requiredKeyId_(std::move(keyId)) {
  locked_ = !requiredKeyId_.empty();
}
// Describe the treasure room, indicating if it's locked
std::string TreasureRoom::describe() const {
  std::ostringstream ss;
  ss << Room::describe();
  if (locked_) {
    ss << "[LOCKED] Keyhole for: " << requiredKeyId_ << ".\n";
  } else {
    ss << "[UNLOCKED] The door is unlocked.\n";
  }
  return ss.str();
}
// Check if the room requires a key
bool TreasureRoom::requiresKey() const { return !requiredKeyId_.empty(); }
std::string TreasureRoom::getRequiredKeyName() const { return requiredKeyId_; }
bool TreasureRoom::isLocked() const { return locked_; }
// Try to unlock the room with the given item name
bool TreasureRoom::unlock(const std::string &itemName) {
  if (!locked_) return true;
  if (itemName == requiredKeyId_) {
    locked_ = false;
    return true;
  }
  return false;
}
