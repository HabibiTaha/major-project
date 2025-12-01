#include "TreasureRoom.hpp"
#include <sstream>

TreasureRoom::TreasureRoom(std::string id, std::string name, std::string description, std::string requiredKeyId)
: Room(std::move(id), std::move(name), std::move(description)), requiredKeyId_(std::move(requiredKeyId)) {
    // If it requires a key, it starts locked
    locked_ = !requiredKeyId_.empty();
}

std::string TreasureRoom::describe() const {
    std::ostringstream ss;
    ss << Room::describe();
    if(locked_) {
        ss << "[LOCKED] The door is locked firmly. It has a keyhole for: " << requiredKeyId_ << ".\n";
    } else {
        ss << "[UNLOCKED] The door is unlocked.\n";
    }
    return ss.str();
}
// check if the room requires a key
bool TreasureRoom::requiresKey() const { return !requiredKeyId_.empty(); }
std::string TreasureRoom::getRequiredKeyName() const { return requiredKeyId_; }
bool TreasureRoom::isLocked() const { return locked_; }
// attempt to unlock the room with the given item name
bool TreasureRoom::unlock(const std::string &itemName) {
    if(!locked_) return true; // Already unlocked
    if(itemName == requiredKeyId_) {
        locked_ = false;
        return true;
    }
    return false;
}
