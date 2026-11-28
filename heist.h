#ifndef HEIST_H
#define HEIST_H

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <cctype>
#include <cstring>

using namespace std;

// Class Begin: GameException
// This exception keeps game-related errors consistent and easy to report.
// It is utilized by the board, racks, and game engine for invalid operations.
class GameException {
    string message;
public:
    GameException(const string& msg);
    const string& what() const;
};

// Class Begin: WordRow
// This enumeration identifies which word receives a clue letter.
enum WordRow { WORD_ONE = 1, WORD_TWO = 2 };

// Class Begin: GameState
// This enumeration tracks the current state of the game engine.
enum GameState { MENU, PLAYING, WON, LOST, EXIT_GAME };

// Class Begin: MenuChoice
// This enumeration represents the choices available on the main menu.
enum MenuChoice { NEW_GAME = 1, SCORE_BOARD, ABOUT_GAME, RULES, EXIT_CHOICE };

// Class Begin: Tile
// A Tile stores one letter and whether its board slot has been filled.
// It is utilized by both clue racks and the Scrabble board.
struct Tile {
    char tileLetter;
    bool filled;
    Tile(char letter = ' ', bool isFilled = false);
    bool operator==(const Tile& other) const;
    friend ostream& operator<<(ostream& out, const Tile& tile);
    friend istream& operator>>(istream& in, Tile& tile);
};

// Class Begin: Clue
// A Clue carries a letter, its one-based board position, and its target row.
// It is utilized to transfer information from a location or character to Scrabble.
struct Clue {
    char clueLetter;
    int cluePosition;
    WordRow clueRow;
    Clue(char letter = ' ', int position = 0, WordRow row = WORD_ONE);
};

// Class Begin: Location
// A Location stores one place in the cottage and its assigned Word 1 clue.
// The search flag is utilized to prevent repeated collection of the same tile.
struct Location {
    string locName;
    char letterClueLoc;
    int boardPosLoc;
    WordRow locRow;
    bool locSearchFlag;
    Location();
    friend ostream& operator<<(ostream& out, const Location& location);
    friend istream& operator>>(istream& in, Location& location);
};

// Class Begin: DynamicArray
// This generic array utilizes dynamic memory instead of built-in STL containers.
// It is reused by the cottage, Scrabble board, and tile racks.
template <class T>
class DynamicArray {
    T* data;
    int count;
    int capacity;
    void grow() {
        int newCapacity = (capacity == 0) ? 4 : capacity * 2;
        T* replacement = new T[newCapacity];
        for (int i = 0; i < count; ++i) replacement[i] = data[i];
        delete[] data;
        data = replacement;
        capacity = newCapacity;
    }
public:
    DynamicArray() : data(NULL), count(0), capacity(0) {}
    DynamicArray(const DynamicArray& other) : data(NULL), count(other.count), capacity(other.capacity) {
        if (capacity > 0) {
            data = new T[capacity];
            for (int i = 0; i < count; ++i) data[i] = other.data[i];
        }
    }
    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            T* replacement = (other.capacity > 0) ? new T[other.capacity] : NULL;
            for (int i = 0; i < other.count; ++i) replacement[i] = other.data[i];
            delete[] data;
            data = replacement;
            count = other.count;
            capacity = other.capacity;
        }
        return *this;
    }
    ~DynamicArray() { delete[] data; }
    void add(const T& value) { if (count == capacity) grow(); data[count++] = value; }
    int size() const { return count; }
    bool empty() const { return count == 0; }
    void clear() { delete[] data; data = NULL; count = 0; capacity = 0; }
    T& operator[](int index) {
        if (index < 0 || index >= count) throw GameException("HEIST ERROR: Array index is out of range.");
        return data[index];
    }
    const T& operator[](int index) const {
        if (index < 0 || index >= count) throw GameException("HEIST ERROR: Array index is out of range.");
        return data[index];
    }
};

// Class Begin: TileRack
// TileRack owns a dynamic collection of collected clue tiles.
// It is utilized to show the detective which letters have been discovered.
class TileRack {
    DynamicArray<Tile> tiles;
public:
    TileRack();
    TileRack(const TileRack& other);
    TileRack& operator=(const TileRack& other);
    void addTile(const Tile& tile);
    void display() const;
    int size() const;
    TileRack operator+(const TileRack& other) const;
    friend ostream& operator<<(ostream& out, const TileRack& rack);
};

// Class Begin: Character
// Character is the abstract base class shared by all people in the cottage.
// Derived classes utilize its common identity and polymorphic display interface.
class Character {
protected:
    string characterName;
    string characterRole;
    string nationality;
    bool isCulprit;
public:
    Character(const string& name = "", const string& role = "", const string& nation = "", bool culprit = false);
    virtual ~Character();
    virtual void display() const = 0;
    string getName() const;
    string getRole() const;
    string getNationality() const;
    bool getIsCulprit() const;
    void setCulprit(bool value);
    friend class GameEngine;
    friend ostream& operator<<(ostream& out, const Character& character);
    friend istream& operator>>(istream& in, Character& character);
};

// Class Begin: Victim
// Victim represents the business owner, who can be interviewed under a condition.
// It overrides display so GameEngine can use Character pointers polymorphically.
class Victim : public Character {
public:
    Victim(const string& name = "", const string& nation = "");
    void display() const;
};

// Class Begin: Suspect
// Suspect is an abstract branch for the seven possible culprits.
// Its virtual inheritance structure prevents duplicate Suspect subobjects in PA.
class Suspect : public Character {
public:
    Suspect(const string& name = "", const string& role = "", const string& nation = "", bool culprit = false);
    virtual void display() const = 0;
};

// Class Begin: BusinessRelations
// This branch represents suspects connected to the owner through business.
// Virtual inheritance is utilized to solve the PA diamond inheritance problem.
class BusinessRelations : virtual public Suspect {
public:
    BusinessRelations(const string& name = "", const string& role = "", const string& nation = "", bool culprit = false);
};

// Class Begin: CloseRelations
// This branch represents close family or personal relations of the owner.
// Virtual inheritance is utilized to share one Suspect base with BusinessRelations.
class CloseRelations : virtual public Suspect {
public:
    CloseRelations(const string& name = "", const string& role = "", const string& nation = "", bool culprit = false);
};

// Class Begin: HouseHelp
// HouseHelp represents household staff and supplies their common suspect identity.
// Its derived staff classes override display for runtime polymorphism.
class HouseHelp : public Suspect {
public:
    HouseHelp(const string& name = "", const string& role = "", const string& nation = "", bool culprit = false);
};

// Class Begin: Partner
// Partner represents either of the two business partners.
// It is derived from BusinessRelations and uses the shared Suspect identity.
class Partner : public BusinessRelations {
public:
    Partner(const string& name = "", const string& role = "", const string& nation = "", bool culprit = false);
    void display() const;
};

// Class Begin: PersonalAssistant
// PA inherits both business and close relations, demonstrating a diamond hierarchy.
// The virtual Suspect base ensures only one Character identity is stored.
class PersonalAssistant : public BusinessRelations, public CloseRelations {
public:
    PersonalAssistant(const string& name = "", const string& nation = "", bool culprit = false);
    void display() const;
};

// Class Begin: Cook
// Cook represents one household staff suspect and its display behavior.
// It inherits common staff data from HouseHelp.
class Cook : public HouseHelp {
public:
    Cook(const string& name = "", const string& nation = "", bool culprit = false);
    void display() const;
};

// Class Begin: Guard
// Guard represents one household staff suspect and its display behavior.
// It inherits common staff data from HouseHelp.
class Guard : public HouseHelp {
public:
    Guard(const string& name = "", const string& nation = "", bool culprit = false);
    void display() const;
};

// Class Begin: Servant
// Servant represents one household staff suspect and its display behavior.
// It inherits common staff data from HouseHelp.
class Servant : public HouseHelp {
public:
    Servant(const string& name = "", const string& nation = "", bool culprit = false);
    void display() const;
};

// Class Begin: Child
// Child represents the owner's teenage child in the close-relations branch.
// Its interview threshold is enforced by GameEngine.
class Child : public CloseRelations {
public:
    Child(const string& name = "", const string& nation = "", bool culprit = false);
    void display() const;
};

// Class Begin: Detective
// Detective is the player and stores credibility, turns, and collected clue racks.
// It derives from Character so its identity follows the same polymorphic model.
class Detective : public Character {
    int credibility;
    int turns;
    TileRack rack;
public:
    Detective();
    void reset(const string& name, int startingCredibility);
    void display() const;
    void penalize(int amount);
    void incrementTurn();
    int getCredibility() const;
    int getTurns() const;
    void addTile(const Tile& tile);
    void showRack() const;
};

// Class Begin: Cottage
// Cottage manages the seven locations and their visit status.
// DynamicArray<Location> is utilized as the required reusable template container.
class Cottage {
    DynamicArray<Location> LocCache;
public:
    Cottage();
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    void addLocation(const Location& location);
    int getLocationCount() const;
    bool isSearched(int index) const;
    Location& getLocation(int index);
    const Location& getLocation(int index) const;
    void display() const;
};

// Class Begin: Scrabble
// Scrabble owns two dynamic rows: seven slots for Word 1 and eight for Word 2.
// It validates positions, prevents overwrites, and reveals completed clue words.
class Scrabble {
    DynamicArray<Tile> wordOne;
    DynamicArray<Tile> wordTwo;
    string targetOne;
    string targetTwo;
public:
    Scrabble();
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);
    void configure(const string& first, const string& second);
    void place(const Clue& clue);
    bool isComplete(WordRow row) const;
    string reveal(WordRow row) const;
    void display() const;
    friend ostream& operator<<(ostream& out, const Scrabble& board);
    friend istream& operator>>(istream& in, Scrabble& board);
};

// Class Begin: ScoreEntry
// ScoreEntry represents one persisted detective result from an earlier game.
// It is utilized by LeaderBoard to append and display session history.
struct ScoreEntry {
    string detective;
    string result;
    int credibility;
    int turnsLeft;
    string culprit;
    string date;
};

// Class Begin: LeaderBoard
// LeaderBoard reads and appends results in the persistent score file.
// GameEngine holds it through association so score history survives new games.
class LeaderBoard {
    string fileName;
public:
    LeaderBoard(const string& path = "leader/scoreBoard.txt");
    void display() const;
    void append(const ScoreEntry& entry) const;
};

// Class Begin: GameEngine
// GameEngine is a singleton that coordinates game objects, files, and menus.
// It composes the detective, cottage, board, and racks while associating with LeaderBoard.
class GameEngine {
    static GameEngine* instance;
    GameState state;
    Detective detective;
    Cottage cottage;
    Scrabble board;
    TileRack locationRack;
    TileRack characterRack;
    LeaderBoard scores;
    string culpritRole;
    string culpritName;
    string wordOne;
    string wordTwo;
    bool wordOneSolved;
    bool wordTwoSolved;
    int maxTurns;
    int startingCredibility;
    int wrongTurnPenalty;
    int wrongWordPenalty;
    DynamicArray<string> profileRoles;
    DynamicArray<string> profileWordOne;
    DynamicArray<string> profileWordTwo;
    DynamicArray<string> locationNames;
    DynamicArray<string> characterNames;
    DynamicArray<string> characterRoles;
    DynamicArray<string> characterNations;
    DynamicArray<int> characterW2Positions;
    DynamicArray<string> locationLetterColumns[7];
    DynamicArray<string> characterLetterColumns[7];
    DynamicArray<int> characterInterviewed;
    DynamicArray<int> culpritColumn;
    Character* people[8];
    GameEngine();
    GameEngine(const GameEngine&);
    GameEngine& operator=(const GameEngine&);
    void loadAllData();
    void loadRules();
    void loadProfiles();
    void loadLocations();
    void loadCharacters();
    void createPeople();
    void clearPeople();
    void prepareNewGame();
    void mainMenu();
    void gameMenu();
    void visitLocation();
    void interviewPerson();
    void formWord();
    void accuseSuspect();
    void finishGame(bool won);
    void consumeTurn();
    bool gameOver() const;
    bool canInterview(int index) const;
    string currentDate() const;
    void showRules() const;
    void showAbout() const;
    int readChoice(int minimum, int maximum) const;
    bool askYesNo(const string& prompt) const;
public:
    ~GameEngine();
    static GameEngine& getInstance();
    void run();
};

#endif
