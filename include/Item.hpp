#pragma once
#include <string>
#include <utility>
// The Item class represents an item that can be found in rooms or carried by the player
class Item {
public:
    Item(std::string name, std::string desc) : name_(std::move(name)), desc_(std::move(desc)) {}
    virtual ~Item() = default;

    std::string getName() const { return name_; }
    std::string getDescription() const { return desc_; }
private:
    std::string name_;
    std::string desc_;
};
