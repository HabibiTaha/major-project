#include "TreasureRoom.hpp"
#include <sstream>

TreasureRoom::TreasureRoom(std::string id, std::string name, std::string description, std::string requiredKeyId)
: Room(std::move(id), std::move(name), std::move(description)), requiredKeyId_(std::move(requiredKeyId)) {}

std::string TreasureRoom::describe() const {
    std::ostringstream ss;
    ss << Room::describe();
    if(!requiredKeyId_.empty()) ss << "This room requires key: " << requiredKeyId_ << "\n";
    ss << "Treasure is here!\n";
    return ss.str();
}

bool TreasureRoom::requiresKey() const { return !requiredKeyId_.empty(); }
std::string TreasureRoom::requiredKey() const { return requiredKeyId_; }

bool TreasureRoom::unlockWith(const std::string &itemName) {
    if(requiredKeyId_.empty()) return true; // already unlocked
    if(itemName == requiredKeyId_) {
        requiredKeyId_.clear();
        return true;
    }
    return false;
}
