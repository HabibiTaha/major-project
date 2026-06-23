# PakiMali Adventure Game
Hey there!
Welcome to the PakiMali Adventure Game! This is a large C++ group project developed as part of our academic coursework. It is a modular, CLI-based adventure game featuring custom environment states, interactive NPCs, gameplay directors, and full build automation.

## Team & Contributions
* **Abdurahman Hassan** (`TeamLead/docs`): Project initialization, repository setup, branch strategy, and release management.
* **Rameez Ahmed** (`Designlead/docs`): Visual and structural architecture design, UML diagrams.
* **Numan Numan** (`ClassStructure/EnvironmentDev`): Map design, world terrain, objects, background states, and transitions.
* **Taha Gillani** (`NPCItems/gameplayDirector`): NPC mechanics, items, controls, collision handling, and core gameplay loops.
* **Prince Bansal** (`TestingLead`): Automated testing, bug reporting, and quality assurance.

## Tech Stack
* C++ (Standard: C++17)
* Google Test (for unit testing)
* Doxygen (for documentation generation)
* Makefile (for automated builds and tests)

## Instructions

### 1. Compile and Run the Game
You can compile and run the game using the provided Makefile (works best in Linux or WSL):
```bash
make play_game
./game
```

Alternatively, you can compile manually:
```bash
g++ -std=c++17 -Wall -Wextra -I include -o game src/*.cpp src/project/main.cpp
./game
```

### 2. Run Tests
To compile and execute the Google Test suite:
```bash
make test_game
./test_game
```

### 3. Generate Code Documentation
To generate code documentation using Doxygen:
```bash
make docs
```

### 4. Clean Build Artifacts
To clean all temporary files, objects, and executables:
```bash
make clean
```