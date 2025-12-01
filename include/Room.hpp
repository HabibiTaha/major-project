#pragma once
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include "Item.hpp"
#include "NPC.hpp"

class Player;
// The Room class represents a location in the game world
class Room {
public:
    using Ptr = std::shared_ptr<Room>;
    Room(std::string id, std::string name, std::string description);
    virtual ~Room() = default;

    std::string getId() const;
    std::string getName() const;
    virtual std::string describe() const;

    // Exits
    void addExit(const std::string &direction, const Ptr &room);
    std::vector<std::string> getExitDirections() const;
    Ptr getExit(const std::string &direction) const;

    // Items
    void addItem(std::shared_ptr<Item> item);
    std::vector<std::shared_ptr<Item>> getItems() const;
    bool removeItem(const std::string &itemName);
    std::shared_ptr<Item> takeItem(const std::string &itemName);

    // NPCs
    void addNPC(std::shared_ptr<NPC> npc);
    std::vector<std::shared_ptr<NPC>> getNPCs() const;

    // INTERACTION: This allows specific rooms to affect the player
    virtual void onEnter(Player& player);

    // Lighting
    void setLit(bool on);
    bool isLit() const;

protected:
    std::string id_;
    std::string name_;
    std::string description_;
    std::unordered_map<std::string, Ptr> exits_;
    std::vector<std::shared_ptr<Item>> items_;
    std::vector<std::shared_ptr<NPC>> npcs_;
    bool lit_ = true;
};
