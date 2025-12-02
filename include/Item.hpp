#pragma once
#include <string>
#include <utility>
// Item class representing an item in the game
class Item {
 public:
  Item(std::string name, std::string desc)
      : name_(std::move(name)), desc_(std::move(desc)) {}
  virtual ~Item() = default;

  std::string getName() const { return name_; }
  std::string getDescription() const { return desc_; }

 private:
  std::string name_;
  std::string desc_;
};
