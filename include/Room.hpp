#pragma once
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include "Item.hpp"
#include "NPC.hpp"

class Room {
public:
    using Ptr = std::shared_ptr<Room>;
    Room(std::string id, std::string name, std::string description);
    virtual ~Room() = default;

    std::string getId() const;
    std::string getName() const;
    virtual std::string describe() const;

    void addExit(const std::string &direction, const Ptr &room);
    std::vector<std::string> getExitDirections() const;
    Ptr getExit(const std::string &direction) const;

    void addItem(std::shared_ptr<Item> item);
    std::vector<std::shared_ptr<Item>> getItems() const;

    // remove by item name; returns true if removed
    bool removeItem(const std::string &itemName);

    // take (remove and return) an item by name; returns nullptr if not found
    std::shared_ptr<Item> takeItem(const std::string &itemName);

    void addNPC(std::shared_ptr<NPC> npc);
    std::vector<std::shared_ptr<NPC>> getNPCs() const;

    // Hook for room-specific behavior when player enters.
    virtual void onEnter();

    // lighting
    void setLit(bool on);
    bool isLit() const;

    // whether this room **requires** a light source to safely navigate/see
    void setRequiresLight(bool required);
    bool requiresLight() const;

protected:
    std::string id_;
    std::string name_;
    std::string description_;
    std::unordered_map<std::string, Ptr> exits_;
    std::vector<std::shared_ptr<Item>> items_;
    std::vector<std::shared_ptr<NPC>> npcs_;
    bool lit_ = true;            // whether the room is currently lit
    bool requiresLight_ = false; // whether the room requires a light source
};
