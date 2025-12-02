#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include <vector>
#include "Room.hpp"
// World class managing all rooms in the game
class World {
 public:
  void addRoom(const Room::Ptr &room);
  std::shared_ptr<Room> getRoom(const std::string &id) const;
  bool connectRooms(const std::string &fromId, const std::string &dir,
                    const std::string &toId);
  std::vector<std::string> listRooms() const;

 private:
  std::unordered_map<std::string, Room::Ptr> rooms_;
};
