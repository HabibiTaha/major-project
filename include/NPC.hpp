#pragma once
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <utility>
// NPC class representing a non-player character in the game
class NPC {
 public:
  NPC(std::string name, std::string dialogue,
      std::string riddle = "", std::string answer = "")
      : name_(std::move(name)), dialogue_(std::move(dialogue)),
        riddle_(std::move(riddle)), answer_(std::move(answer)) {}

  std::string getName() const { return name_; }

  std::string talk() const {
    if (hasRiddle() && !solved_) {
      return dialogue_ + "\n[RIDDLE]: " + riddle_;
    }
    if (hasRiddle() && solved_) {
      return "Good luck with your adventure!";
    }
    return dialogue_;
  }
// Check if NPC has a riddle
  bool hasRiddle() const { return !riddle_.empty(); }
  bool isSolved() const { return solved_; }

  bool tryAnswer(const std::string& ans) {
    if (ans == answer_) {
      solved_ = true;
      return true;
    }
    return false;
  }
// Provide a random hint for the riddle
  std::string getRandomHint() const {
    std::vector<std::string> hints = {
        "The answer to the first puzzle is a musical instrument with keys.",
        "The Sphinx will eat you if you don't say 'towel'.",
        "The Alchemist in the lab loves a good 'joke'.",
        "You need a 'sun' in your solar system.",
        "The Library answer is something you read."
    };
    int idx = std::rand() % hints.size();
    return hints[idx];
  }

 private:
  std::string name_;
  std::string dialogue_;
  std::string riddle_;
  std::string answer_;
  bool solved_ = false;
};
