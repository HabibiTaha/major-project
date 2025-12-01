#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include <vector>
#include "Room.hpp"
// The World class manages all rooms and their connections
class World {
public:
    void addRoom(const Room::Ptr &room);
    std::shared_ptr<Room> getRoom(const std::string &id) const;
    bool connectRooms(const std::string &fromId, const std::string &direction, const std::string &toId);
    std::vector<std::string> listRooms() const;
private:
    std::unordered_map<std::string, Room::Ptr> rooms_;
};
