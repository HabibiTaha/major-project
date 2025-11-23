#include "Room.hpp"
#include <sstream>
#include <algorithm>

Room::Room(std::string id, std::string name, std::string description)
: id_(std::move(id)), name_(std::move(name)), description_(std::move(description)), lit_(true) {}

std::string Room::getId() const { return id_; }
std::string Room::getName() const { return name_; }
std::string Room::describe() const {
    std::ostringstream ss;
    ss << name_ << "\n" << description_ << "\n";
    if(!items_.empty()) {
        ss << "Items here: ";
        for(auto &i : items_) ss << i->getName() << " ";
        ss << "\n";
    }
    if(!npcs_.empty()) {
        ss << "People here: ";
        for(auto &n : npcs_) ss << n->getName() << " ";
        ss << "\n";
    }
    ss << "Exits: ";
    for(auto &e : exits_) ss << e.first << " ";
    ss << "\n";
    return ss.str();
}

void Room::addExit(const std::string &direction, const Ptr &room) {
    exits_[direction] = room;
}
std::vector<std::string> Room::getExitDirections() const {
    std::vector<std::string> out;
    for(auto &p : exits_) out.push_back(p.first);
    return out;
}
Room::Ptr Room::getExit(const std::string &direction) const {
    auto it = exits_.find(direction);
    if(it==exits_.end()) return nullptr;
    return it->second;
}

void Room::addItem(std::shared_ptr<Item> item) { items_.push_back(item); }
std::vector<std::shared_ptr<Item>> Room::getItems() const { return items_; }

bool Room::removeItem(const std::string &itemName) {
    auto it = std::find_if(items_.begin(), items_.end(),
        [&](const std::shared_ptr<Item>& itmp){ return itmp->getName() == itemName; });
    if(it == items_.end()) return false;
    items_.erase(it);
    return true;
}

std::shared_ptr<Item> Room::takeItem(const std::string &itemName) {
    auto it = std::find_if(items_.begin(), items_.end(),
        [&](const std::shared_ptr<Item>& itmp){ return itmp->getName() == itemName; });
    if(it == items_.end()) return nullptr;
    auto out = *it;
    items_.erase(it);
    return out;
}

void Room::addNPC(std::shared_ptr<NPC> npc) { npcs_.push_back(npc); }
std::vector<std::shared_ptr<NPC>> Room::getNPCs() const { return npcs_; }

void Room::onEnter() {
    // Default: nothing.
}

void Room::setLit(bool on) { lit_ = on; }
bool Room::isLit() const { return lit_; }
