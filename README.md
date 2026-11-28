# The Locker Heist 🕵️‍♂️🔍

A console-based detective mystery game written in C++ using Object-Oriented Programming (OOP) principles for **CL1004 - Object Oriented Programming (Fall 2026)**.

## 📖 About the Game
A wealthy business owner hosted a party at their cottage. During the party, a locker hidden behind a bookshelf in the Study Room was robbed. Eight people were present, and one is responsible for the theft. Hired by the owner's Personal Assistant as a private detective, your mission is to visit **seven cottage locations**, interview **eight people**, collect letter tiles on a **Scrabble board** to form two secret words, and identify the culprit before your credibility or turns run out.

## ✨ OOP Concepts Implemented
* **Encapsulation & Abstraction:** Clean separation of game logic into modular classes (`GameEngine`, `Detective`, `Cottage`, `Scrabble`, `TileRack`, `LeaderBoard`).
* **Inheritance & Polymorphism:** Abstract `Character` base class with derived classes (`Victim`, `Suspect`, `HouseHelp`, `Cook`, `Guard`, `Servant`, `Partner`, `Child`, `Detective`) overriding virtual `display()` methods.
* **Virtual Inheritance (Diamond Problem Resolution):** `PersonalAssistant` inherits from both `BusinessRelations` and `CloseRelations`, which virtually inherit from `Suspect`.
* **Templates & Dynamic Memory:** Custom generic `DynamicArray<T>` container built without STL containers, adhering to the Rule of Three.
* **Operator Overloading & Exception Handling:** Custom `GameException` class and overloaded stream (`<<`, `>>`), equality (`==`), subscript (`[]`), and addition (`+`) operators.
* **Singleton Design Pattern:** `GameEngine` uses a singleton instance to coordinate game state, file I/O, and user menus.

## 📂 Project Structure
* `main.cpp` – Program entry point
* `heist.h` – Class declarations, structs, enums, and `DynamicArray<T>` template
* `heist.cpp` – Class implementations and game engine logic
* `clue.txt`, `locations.txt`, `characters.txt` – Game profiles, clues, and character data
* `rules.txt` – Configurable game settings (max turns, credibility, penalties)
* `about.txt` – Course, developer, and game overview
* `leader/scoreBoard.txt` – Persistent game score history

## 🚀 How to Compile and Run

### Using GCC / G++ (Terminal / Command Prompt)
Ensure your terminal is inside the project directory so the program can load the `.txt` data files:
```bash
g++ -std=c++11 main.cpp heist.cpp -o locker_heist
./locker_heist
