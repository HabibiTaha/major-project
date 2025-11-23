#pragma once
#include <string>

class NPC {
public:
    NPC(std::string name, std::string dialogue): name_(std::move(name)), dialogue_(std::move(dialogue)) {}
    std::string getName() const { return name_; }
    std::string talk() const { return dialogue_; }
private:
    std::string name_;
    std::string dialogue_;
};
