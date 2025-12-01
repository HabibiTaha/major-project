#include "World.hpp"
// Add a room to the world
void World::addRoom(const Room::Ptr &room) {
    rooms_[room->getId()] = room;
}

std::shared_ptr<Room> World::getRoom(const std::string &id) const {
    auto it = rooms_.find(id);
    if(it==rooms_.end()) return nullptr;
    return it->second;
}
// Connect two rooms in a given direction
bool World::connectRooms(const std::string &fromId, const std::string &direction, const std::string &toId) {
    auto f = getRoom(fromId);
    auto t = getRoom(toId);
    if(!f || !t) return false;
    f->addExit(direction, t);
    return true;
}
// List all room IDs in the world
std::vector<std::string> World::listRooms() const {
    std::vector<std::string> out;
    for(auto &p : rooms_) out.push_back(p.first);
    return out;
}
