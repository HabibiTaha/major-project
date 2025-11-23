# Template for CPSC2720 Major Project: Text Based Adventure Game
Last Updated: 2025-10-10 by Nicole Wilson [n.wilson@uleth.ca]

Notes:

* The Makefile and .gitlab-ci.yml files are set up to run on Ubuntu.
* The .gitlab-ci.yml file uses the targets in the Makefile.
* These are the tools/commands/apps used:
  * Compiler: g++ (C++ 14)
  * Style Check: cpplint
  * Static Check: cppcheck
  * Coverage Check: gcov/lcov
  * Memory Check: valgrind
  * Unit Test: gtest 
  * Documentation: doxygen
* See the version report on the pipeline.

Certain assumptions have been made:
* One repo contains the files for one project.
* All unit testing files are found in <code>test/</code> including <code>main.cpp</code>.
* All header files for the project are found in <code>include/</code> and named <code>*.hpp</code>, every class must have a header file.
* All project source files for the project are named <code>*.cpp</code>.
  * Any needed source files that correspond to header files are found in <code>src/</code>.
  * There is a <code>main.cpp</code> found in <code>src/project/</code>.

* Large Group Project PakiMali Adventure Game

* Team and Contributions

* Abdurahman(Team Lead)
Responsible for creating repo, initializing the project structure, setting up branches, permissions, and ensuring the team has a clean and organized development environment. 

* Rameez(Design Lead)
Creates diagrams and overall visual + structural design ensuring that the developers know what they are building before implementation begins.

* Numan(Environment Developer)
Implements the game world/environment setup such as maps, terrain, object placement, backgrounds, and scene transitions. Provides the foundational environment assets required for gameplay logic.

* Taha(Gameplay Developer)
Works on character mechanics, interactions, controls, collision systems, and core gameplay logic. Integrates these systems into the environment created by Developer 3.

* Prince(Testing Lead)
Runs testing cycles, identifies bugs, verifies feature functionality, and ensures the project meets quality standards. Works closely with developers to ensure issues are resolved before final submission.

Group Members- Abdurahman Hassan, Rameez Ahmed, Numan Numan, Thah Gillani, Prince Bansal