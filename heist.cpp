#include "heist.h"

// Class Begin: GameException implementation
GameException::GameException(const string& msg) : message(msg) {}
const string& GameException::what() const { return message; }

// Class Begin: Tile implementation
Tile::Tile(char letter, bool isFilled) : tileLetter(letter), filled(isFilled) {}
bool Tile::operator==(const Tile& other) const { return tileLetter == other.tileLetter && filled == other.filled; }
ostream& operator<<(ostream& out, const Tile& tile) { out << tile.tileLetter; return out; }
istream& operator>>(istream& in, Tile& tile) { in >> tile.tileLetter; tile.filled = true; return in; }

// Class Begin: Clue implementation
Clue::Clue(char letter, int position, WordRow row) : clueLetter(letter), cluePosition(position), clueRow(row) {}

// Class Begin: Location implementation
Location::Location() : letterClueLoc(' '), boardPosLoc(0), locRow(WORD_ONE), locSearchFlag(false) {}
ostream& operator<<(ostream& out, const Location& location) {
    out << location.locName << " | Letter: " << location.letterClueLoc << " | Position: " << location.boardPosLoc;
    return out;
}
istream& operator>>(istream& in, Location& location) {
    in >> location.locName >> location.letterClueLoc >> location.boardPosLoc;
    return in;
}

// Class Begin: TileRack implementation
TileRack::TileRack() {}
TileRack::TileRack(const TileRack& other) : tiles(other.tiles) {}
TileRack& TileRack::operator=(const TileRack& other) { if (this != &other) tiles = other.tiles; return *this; }
void TileRack::addTile(const Tile& tile) { tiles.add(tile); }
void TileRack::display() const {
    if (tiles.empty()) { cout << "(empty)"; return; }
    for (int i = 0; i < tiles.size(); ++i) cout << "[" << tiles[i].tileLetter << "] ";
}
int TileRack::size() const { return tiles.size(); }
TileRack TileRack::operator+(const TileRack& other) const {
    TileRack combined;
    for (int i = 0; i < tiles.size(); ++i) combined.addTile(tiles[i]);
    combined.addTile(Tile(' ', true));
    for (int i = 0; i < other.tiles.size(); ++i) combined.addTile(other.tiles[i]);
    return combined;
}
ostream& operator<<(ostream& out, const TileRack& rack) { rack.display(); return out; }

// Class Begin: Character implementation
Character::Character(const string& name, const string& role, const string& nation, bool culprit)
    : characterName(name), characterRole(role), nationality(nation), isCulprit(culprit) {}
Character::~Character() {}
string Character::getName() const { return characterName; }
string Character::getRole() const { return characterRole; }
string Character::getNationality() const { return nationality; }
bool Character::getIsCulprit() const { return isCulprit; }
void Character::setCulprit(bool value) { isCulprit = value; }
ostream& operator<<(ostream& out, const Character& character) {
    out << character.characterName << " (" << character.characterRole << ", " << character.nationality << ")";
    return out;
}
istream& operator>>(istream& in, Character& character) {
    in >> character.characterName >> character.characterRole >> character.nationality;
    return in;
}

// Class Begin: Character hierarchy implementation
Victim::Victim(const string& name, const string& nation) : Character(name, "Victim", nation, false) {}
void Victim::display() const { cout << characterName << " (Business Owner / Victim, " << nationality << ")"; }
Suspect::Suspect(const string& name, const string& role, const string& nation, bool culprit)
    : Character(name, role, nation, culprit) {}
BusinessRelations::BusinessRelations(const string& name, const string& role, const string& nation, bool culprit)
    : Suspect(name, role, nation, culprit) {}
CloseRelations::CloseRelations(const string& name, const string& role, const string& nation, bool culprit)
    : Suspect(name, role, nation, culprit) {}
HouseHelp::HouseHelp(const string& name, const string& role, const string& nation, bool culprit)
    : Suspect(name, role, nation, culprit) {}
Partner::Partner(const string& name, const string& role, const string& nation, bool culprit)
    : BusinessRelations(name, role, nation, culprit) {}
void Partner::display() const { cout << characterName << " (" << characterRole << ", " << nationality << ")"; }
PersonalAssistant::PersonalAssistant(const string& name, const string& nation, bool culprit)
    : Suspect(name, "PA", nation, culprit), BusinessRelations(name, "PA", nation, culprit),
      CloseRelations(name, "PA", nation, culprit) {}
void PersonalAssistant::display() const { cout << characterName << " (PA, " << nationality << ")"; }
Cook::Cook(const string& name, const string& nation, bool culprit)
    : HouseHelp(name, "Cook", nation, culprit) {}
void Cook::display() const { cout << characterName << " (Cook, " << nationality << ")"; }
Guard::Guard(const string& name, const string& nation, bool culprit)
    : HouseHelp(name, "Guard", nation, culprit) {}
void Guard::display() const { cout << characterName << " (Guard, " << nationality << ")"; }
Servant::Servant(const string& name, const string& nation, bool culprit)
    : HouseHelp(name, "Servant", nation, culprit) {}
void Servant::display() const { cout << characterName << " (Servant, " << nationality << ")"; }
Child::Child(const string& name, const string& nation, bool culprit)
    : CloseRelations(name, "Child", nation, culprit) {}
void Child::display() const { cout << characterName << " (Owner's Child, " << nationality << ")"; }

// Class Begin: Detective implementation
Detective::Detective() : Character("", "Detective", "", false), credibility(100), turns(0) {}
void Detective::reset(const string& name, int startingCredibilityValue) {
    characterName = name; characterRole = "Detective"; nationality = "Private Investigator";
    isCulprit = false; credibility = startingCredibilityValue; turns = 0; rack = TileRack();
}
void Detective::display() const { cout << characterName << " (Detective)"; }
void Detective::penalize(int amount) { credibility -= amount; if (credibility < 0) credibility = 0; }
void Detective::incrementTurn() { ++turns; }
int Detective::getCredibility() const { return credibility; }
int Detective::getTurns() const { return turns; }
void Detective::addTile(const Tile& tile) { rack.addTile(tile); }
void Detective::showRack() const { cout << rack; }

// Class Begin: Cottage implementation
Cottage::Cottage() {}
Cottage::Cottage(const Cottage& other) : LocCache(other.LocCache) {}
Cottage& Cottage::operator=(const Cottage& other) { if (this != &other) LocCache = other.LocCache; return *this; }
void Cottage::addLocation(const Location& location) { LocCache.add(location); }
int Cottage::getLocationCount() const { return LocCache.size(); }
bool Cottage::isSearched(int index) const { return LocCache[index].locSearchFlag; }
Location& Cottage::getLocation(int index) { return LocCache[index]; }
const Location& Cottage::getLocation(int index) const { return LocCache[index]; }
void Cottage::display() const {
    cout << "\n========== LOCATION MENU ==========\n";
    for (int i = 0; i < LocCache.size(); ++i)
        cout << "[" << i + 1 << "] " << LocCache[i].locName << " -- " << (LocCache[i].locSearchFlag ? "SEARCHED" : "NOT Searched") << "\n";
    cout << "===================================\n";
}

// Class Begin: Scrabble implementation
Scrabble::Scrabble() {}
Scrabble::Scrabble(const Scrabble& other)
    : wordOne(other.wordOne), wordTwo(other.wordTwo), targetOne(other.targetOne), targetTwo(other.targetTwo) {}
Scrabble& Scrabble::operator=(const Scrabble& other) {
    if (this != &other) { wordOne = other.wordOne; wordTwo = other.wordTwo; targetOne = other.targetOne; targetTwo = other.targetTwo; }
    return *this;
}
void Scrabble::configure(const string& first, const string& second) {
    wordOne.clear(); wordTwo.clear(); targetOne = first; targetTwo = second;
    for (int i = 0; i < 7; ++i) wordOne.add(Tile());
    for (int i = 0; i < 8; ++i) wordTwo.add(Tile());
}
void Scrabble::place(const Clue& clue) {
    DynamicArray<Tile>& row = (clue.clueRow == WORD_ONE) ? wordOne : wordTwo;
    if (clue.cluePosition < 1 || clue.cluePosition > row.size()) throw GameException("HEIST ERROR: The clue position is invalid.");
    int index = clue.cluePosition - 1;
    if (row[index].filled) throw GameException("HEIST ERROR: This Scrabble slot is already filled.");
    row[index] = Tile(clue.clueLetter, true);
}
bool Scrabble::isComplete(WordRow row) const {
    const DynamicArray<Tile>& selected = (row == WORD_ONE) ? wordOne : wordTwo;
    if (selected.empty()) return false;
    for (int i = 0; i < selected.size(); ++i) if (!selected[i].filled) return false;
    return true;
}
string Scrabble::reveal(WordRow row) const {
    if (!isComplete(row)) throw GameException("HEIST ERROR: The selected word row is not complete yet.");
    const DynamicArray<Tile>& selected = (row == WORD_ONE) ? wordOne : wordTwo;
    string result;
    for (int i = 0; i < selected.size(); ++i) result += selected[i].tileLetter;
    return result;
}
void Scrabble::display() const {
    cout << "\n              SCRABBLE BOARD\nWord 1: ";
    for (int i = 0; i < wordOne.size(); ++i) cout << "[" << (wordOne[i].filled ? wordOne[i].tileLetter : ' ') << "] ";
    cout << (isComplete(WORD_ONE) ? " COMPLETE" : "") << "\nWord 2: ";
    for (int i = 0; i < wordTwo.size(); ++i) cout << "[" << (wordTwo[i].filled ? wordTwo[i].tileLetter : ' ') << "] ";
    cout << (isComplete(WORD_TWO) ? " COMPLETE" : "") << "\n";
}
ostream& operator<<(ostream& out, const Scrabble& board) { board.display(); return out; }
istream& operator>>(istream& in, Scrabble& board) {
    string firstWord, secondWord;
    in >> firstWord >> secondWord;
    if (in) board.configure(firstWord, secondWord);
    return in;
}

// Class Begin: LeaderBoard implementation
LeaderBoard::LeaderBoard(const string& path) : fileName(path) {}
void LeaderBoard::display() const {
    ifstream file(fileName.c_str());
    if (!file) { cout << "No score history found yet.\n"; return; }
    string line;
    cout << "\n================ LEADER / SCORE BOARD ================\n";
    while (getline(file, line)) cout << line << "\n";
    cout << "=======================================================\n";
    file.close();
}
void LeaderBoard::append(const ScoreEntry& entry) const {
    ofstream file(fileName.c_str(), ios::app);
    if (!file) throw GameException("HEIST ERROR: Could not open leader/scoreBoard.txt for writing.");
    file << entry.detective << "|" << entry.result << "|" << entry.credibility << "|";
    if (entry.turnsLeft < 10) file << "0";
    file << entry.turnsLeft << "|" << entry.culprit << "|" << entry.date << "\n";
    file.close();
}

// Class Begin: GameEngine implementation
GameEngine* GameEngine::instance = NULL;
GameEngine::GameEngine() : state(MENU), scores("leader/scoreBoard.txt"), wordOneSolved(false), wordTwoSolved(false),
    maxTurns(25), startingCredibility(100), wrongTurnPenalty(5), wrongWordPenalty(10) {
    for (int i = 0; i < 8; ++i) people[i] = NULL;
    loadAllData();
}
GameEngine::~GameEngine() { clearPeople(); }
GameEngine& GameEngine::getInstance() { if (instance == NULL) instance = new GameEngine(); return *instance; }
void GameEngine::clearPeople() { for (int i = 0; i < 8; ++i) { delete people[i]; people[i] = NULL; } }

// Split a pipe-delimited row without relying on STL containers.
static int splitPipe(const string& line, string fields[], int maximum) {
    int count = 0; string field;
    for (size_t i = 0; i <= line.length(); ++i) {
        if (i == line.length() || line[i] == '|') {
            if (count < maximum) fields[count++] = field;
            field.clear();
        } else field += line[i];
    }
    return count;
}
static string trimText(const string& value) {
    size_t first = 0, last = value.length();
    while (first < last && isspace(static_cast<unsigned char>(value[first]))) ++first;
    while (last > first && isspace(static_cast<unsigned char>(value[last - 1]))) --last;
    return value.substr(first, last - first);
}
void GameEngine::loadAllData() { loadRules(); loadProfiles(); loadLocations(); loadCharacters(); }
void GameEngine::loadRules() {
    ifstream file("rules.txt");
    if (!file) { cout << "Rules file missing; default rules will be used.\n"; return; }
    string line;
    while (getline(file, line)) {
        size_t equal = line.find('=');
        if (equal == string::npos) continue;
        string key = trimText(line.substr(0, equal));
        string value = trimText(line.substr(equal + 1));
        if (key == "Max_Turns") maxTurns = atoi(value.c_str());
        else if (key == "Starting_Credibility") startingCredibility = atoi(value.c_str());
        else if (key == "Every_Wrong_Turn") { wrongTurnPenalty = atoi(value.c_str()); if (wrongTurnPenalty < 0) wrongTurnPenalty = -wrongTurnPenalty; }
        else if (key == "Every_Wrong_Word") { wrongWordPenalty = atoi(value.c_str()); if (wrongWordPenalty < 0) wrongWordPenalty = -wrongWordPenalty; }
    }
    if (maxTurns <= 0 || startingCredibility <= 0 || wrongTurnPenalty < 0 || wrongWordPenalty < 0) {
        maxTurns = 25; startingCredibility = 100; wrongTurnPenalty = 5; wrongWordPenalty = 10;
        cout << "Rules file values were invalid; default rules will be used.\n";
    }
    file.close();
}
void GameEngine::loadProfiles() {
    ifstream file("clue.txt");
    if (!file) throw GameException("HEIST ERROR: clue.txt was not found.");
    string line; getline(file, line);
    while (getline(file, line)) {
        string fields[4];
        if (splitPipe(line, fields, 4) >= 3) {
            profileRoles.add(trimText(fields[0]));
            profileWordOne.add(trimText(fields[1]));
            profileWordTwo.add(trimText(fields[2]));
        }
    }
    file.close();
    if (profileRoles.size() != 7) throw GameException("HEIST ERROR: clue.txt must contain exactly seven culprit profiles.");
}
void GameEngine::loadLocations() {
    ifstream file("locations.txt");
    if (!file) throw GameException("HEIST ERROR: locations.txt was not found.");
    string line; getline(file, line);
    while (getline(file, line)) {
        string fields[10];
        int n = splitPipe(line, fields, 10);
        if (n < 9) continue;
        Location location;
        location.locName = trimText(fields[0]);
        location.boardPosLoc = atoi(trimText(fields[1]).c_str());
        location.locRow = WORD_ONE;
        location.letterClueLoc = ' ';
        cottage.addLocation(location);
        locationNames.add(location.locName);
        for (int c = 0; c < 7; ++c) locationLetterColumns[c].add(trimText(fields[c + 2]));
    }
    file.close();
    if (cottage.getLocationCount() != 7) throw GameException("HEIST ERROR: locations.txt must contain seven locations.");
}
void GameEngine::loadCharacters() {
    ifstream file("characters.txt");
    if (!file) throw GameException("HEIST ERROR: characters.txt was not found.");
    string line; getline(file, line);
    while (getline(file, line)) {
        string fields[14];
        int n = splitPipe(line, fields, 14);
        if (n < 12) continue;
        characterNames.add(trimText(fields[0]));
        characterRoles.add(trimText(fields[1]));
        characterNations.add(trimText(fields[2]));
        characterW2Positions.add(atoi(trimText(fields[3]).c_str()));
        for (int c = 0; c < 7; ++c) characterLetterColumns[c].add(trimText(fields[c + 4]));
    }
    file.close();
    if (characterNames.size() != 8) throw GameException("HEIST ERROR: characters.txt must contain eight people, including the victim.");
}
void GameEngine::createPeople() {
    clearPeople();
    for (int i = 0; i < 8; ++i) {
        string name = characterNames[i], role = characterRoles[i], nation = characterNations[i];
        bool culprit = (i > 0 && role == culpritRole);
        if (i == 0) people[i] = new Victim(name, nation);
        else if (role == "Cook") people[i] = new Cook(name, nation, culprit);
        else if (role == "Guard") people[i] = new Guard(name, nation, culprit);
        else if (role == "Servant") people[i] = new Servant(name, nation, culprit);
        else if (role == "Child") people[i] = new Child(name, nation, culprit);
        else if (role == "Partner 1" || role == "Partner 2") people[i] = new Partner(name, role, nation, culprit);
        else if (role == "PA") people[i] = new PersonalAssistant(name, nation, culprit);
        else throw GameException("HEIST ERROR: An unknown character role was found in characters.txt.");
        if (culprit) culpritName = name;
    }
}
void GameEngine::prepareNewGame() {
    string detectiveName;
    cout << "\nEnter detective name (no spaces; use _ or . instead): ";
    cin >> detectiveName;
    if (detectiveName.length() == 0) throw GameException("HEIST ERROR: Detective name cannot be empty.");
    for (size_t i = 0; i < detectiveName.length(); ++i)
        if (isspace(static_cast<unsigned char>(detectiveName[i]))) throw GameException("HEIST ERROR: Use underscore or dot instead of spaces in the detective name.");
    detective.reset(detectiveName, startingCredibility);
    cottage = Cottage();
    for (int i = 0; i < locationNames.size(); ++i) {
        Location location;
        location.locName = locationNames[i]; location.boardPosLoc = i + 1;
        cottage.addLocation(location);
    }
    locationRack = TileRack(); characterRack = TileRack();
    characterInterviewed.clear();
    for (int i = 0; i < 8; ++i) characterInterviewed.add(0);
    int selected = rand() % 7;
    culpritRole = profileRoles[selected]; wordOne = profileWordOne[selected]; wordTwo = profileWordTwo[selected];
    wordOneSolved = false; wordTwoSolved = false;
    culpritName = "Unknown";
    createPeople();
    board.configure(wordOne, wordTwo);
    state = PLAYING;
    cout << "\nA culprit has been secretly chosen. The investigation begins!\n";
    cout << "Rules: " << maxTurns << " turns, " << startingCredibility << " credibility, -" << wrongTurnPenalty
         << " for a wrong step, -" << wrongWordPenalty << " for a wrong word.\n";
    gameMenu();
}
int GameEngine::readChoice(int minimum, int maximum) const {
    int choice;
    if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); throw GameException("HEIST ERROR: Please enter a valid numeric menu choice."); }
    if (choice < minimum || choice > maximum) throw GameException("HEIST ERROR: The selected menu option is out of range.");
    return choice;
}
bool GameEngine::askYesNo(const string& prompt) const {
    char answer;
    cout << prompt << " (Y/N): "; cin >> answer;
    answer = static_cast<char>(toupper(static_cast<unsigned char>(answer)));
    if (answer != 'Y' && answer != 'N') throw GameException("HEIST ERROR: Enter Y or N.");
    return answer == 'Y';
}
void GameEngine::consumeTurn() { detective.incrementTurn(); }
bool GameEngine::gameOver() const { return detective.getCredibility() <= 0 || detective.getTurns() >= maxTurns; }
bool GameEngine::canInterview(int index) const {
    int credibility = detective.getCredibility();
    string role = characterRoles[index];
    if (index == 0) return credibility >= 80;
    if (role == "Partner 1" || role == "Partner 2") return credibility >= 50;
    if (role == "PA") return credibility >= 35;
    if (role == "Child") return credibility >= 75;
    return true;
}
void GameEngine::visitLocation() {
    cottage.display(); cout << "Select a location: ";
    int choice = readChoice(1, cottage.getLocationCount()) - 1;
    Location& location = cottage.getLocation(choice);
    if (location.locSearchFlag) {
        if (!askYesNo("You have already searched this location. View its clue again?")) return;
    } else location.locSearchFlag = true;
    char letter = locationLetterColumns[0].size() ? locationLetterColumns[0][choice][0] : ' ';
    // The selected profile's column index is resolved from the role list.
    int column = 0;
    for (int i = 0; i < profileRoles.size(); ++i) if (profileRoles[i] == culpritRole) column = i;
    letter = locationLetterColumns[column][choice][0];
    int position = choice + 1;
    Clue clue(letter, position, WORD_ONE);
    if (!board.isComplete(WORD_ONE)) {
        bool already = false;
        try { board.place(clue); } catch (const GameException&) { already = true; }
        if (!already) { locationRack.addTile(Tile(letter, true)); detective.addTile(Tile(letter, true)); }
    }
    cout << "Letter " << letter << " collected at position " << position << " of Word 1.\n";
}
void GameEngine::interviewPerson() {
    cout << "\n========== CHARACTER MENU ==========\n";
    for (int i = 0; i < 8; ++i)
        cout << "[" << i + 1 << "] " << characterNames[i] << " (" << characterRoles[i] << ") -- "
             << (characterInterviewed[i] ? "INTERVIEWED" : "NOT Interviewed") << "\n";
    cout << "====================================\nSelect a person: ";
    int index = readChoice(1, 8) - 1;
    if (!canInterview(index)) {
        cout << "Your credibility is too low to interview this person. This step costs credibility.\n";
        detective.penalize(wrongTurnPenalty); return;
    }
    if (characterInterviewed[index]) {
        if (!askYesNo("This person has already been interviewed. View the clue again?")) return;
    } else characterInterviewed[index] = 1;
    int column = 0;
    for (int i = 0; i < profileRoles.size(); ++i) if (profileRoles[i] == culpritRole) column = i;
    char letter = characterLetterColumns[column][index][0];
    int position = characterW2Positions[index];
    Clue clue(letter, position, WORD_TWO);
    try {
        board.place(clue);
        characterRack.addTile(Tile(letter, true)); detective.addTile(Tile(letter, true));
    } catch (const GameException&) {
        // An already-filled position is displayed again without duplicating the tile.
    }
    cout << "Letter " << letter << " collected at position " << position << " of Word 2.\n";
}
void GameEngine::formWord() {
    if (!board.isComplete(WORD_ONE) || !board.isComplete(WORD_TWO)) {
        cout << "Collect all 7 location letters and all 8 character letters before forming words.\n";
        detective.penalize(wrongTurnPenalty); return;
    }
    cout << "[1] Form Word 1\n[2] Form Word 2\nChoose row: ";
    int rowChoice = readChoice(1, 2);
    string answer;
    cout << "Enter the word shown by the letters: "; cin >> answer;
    for (size_t i = 0; i < answer.length(); ++i) answer[i] = static_cast<char>(toupper(static_cast<unsigned char>(answer[i])));
    string expected = (rowChoice == 1) ? wordOne : wordTwo;
    if (answer == expected) {
        cout << "Correct! The word is " << expected << ".\n";
        if (rowChoice == 1) wordOneSolved = true; else wordTwoSolved = true;
        if (wordOneSolved && wordTwoSolved)
            cout << "Both words solved: " << wordOne << " + " << wordTwo << " point to the " << culpritRole << ".\n";
    } else {
        cout << "Incorrect word. Credibility reduced by " << wrongWordPenalty << ".\n";
        detective.penalize(wrongWordPenalty);
    }
}
void GameEngine::accuseSuspect() {
    if (!board.isComplete(WORD_ONE) || !board.isComplete(WORD_TWO) ||
        !wordOneSolved || !wordTwoSolved) {
        cout << "Solve both words before making an accusation.\n";
        detective.penalize(wrongTurnPenalty); return;
    }
    cout << "\nChoose the person you accuse:\n";
    for (int i = 1; i < 8; ++i) cout << "[" << i << "] " << characterNames[i] << " (" << characterRoles[i] << ")\n";
    int selected = readChoice(1, 7);
    consumeTurn();
    if (people[selected]->getIsCulprit()) finishGame(true);
    else {
        cout << "Your accusation is incorrect. Credibility reduced by " << wrongTurnPenalty << ".\n";
        detective.penalize(wrongTurnPenalty);
        if (gameOver()) finishGame(false);
    }
}
string GameEngine::currentDate() const {
    time_t now = time(NULL); tm* local = localtime(&now);
    char buffer[20];
    if (local) strftime(buffer, sizeof(buffer), "%d-%m-%y", local); else strcpy(buffer, "Unknown");
    return string(buffer);
}
void GameEngine::finishGame(bool won) {
    state = won ? WON : LOST;
    cout << "\n====================================================\n";
    cout << "             " << detective.getName() << (won ? " -- YOU WIN!" : " -- YOU LOSE!") << "\n";
    cout << "Final credibility: " << detective.getCredibility() << " | Turns used: " << detective.getTurns()
         << " | Culprit: " << culpritRole << " (" << culpritName << ")\n";
    cout << "====================================================\n";
    ScoreEntry entry;
    entry.detective = detective.getName(); entry.result = won ? "WIN" : "LOSE";
    entry.credibility = detective.getCredibility(); entry.turnsLeft = maxTurns - detective.getTurns();
    if (entry.turnsLeft < 0) entry.turnsLeft = 0;
    entry.culprit = culpritRole; entry.date = currentDate();
    scores.append(entry);
    state = MENU;
}
void GameEngine::gameMenu() {
    while (state == PLAYING) {
        if (gameOver()) { finishGame(false); break; }
        cout << "\nCredibility: " << detective.getCredibility() << " | Turns used: " << detective.getTurns()
             << " | Turns left: " << maxTurns - detective.getTurns() << "\nRack: ";
        detective.showRack(); board.display();
        cout << "\n========== GAME MENU ==========\n[1] Visit a Location\n[2] Interview a Person\n[3] View Scrabble Board (free)\n[4] Form a Word\n[5] Accuse a Suspect\n[6] Quit\nChoice: ";
        try {
            int choice = readChoice(1, 6);
            if (choice == 3) { board.display(); continue; }
            if (choice == 6) { finishGame(false); break; }
            if (choice == 5) { accuseSuspect(); continue; }
            consumeTurn();
            if (choice == 1) visitLocation();
            else if (choice == 2) interviewPerson();
            else if (choice == 4) formWord();
            if (state == PLAYING && gameOver()) finishGame(false);
        } catch (const GameException& error) {
            cout << error.what() << "\n";
            detective.penalize(wrongTurnPenalty);
        }
    }
}
void GameEngine::showRules() const {
    cout << "\n================ GAME RULES ================\n"
         << "1. Visit all seven cottage locations to collect Word 1 (7 letters).\n"
         << "2. Interview eight people, including the victim, to collect Word 2 (8 letters).\n"
         << "3. Place letters at their assigned positions on the Scrabble board.\n"
         << "4. Each wrong step costs " << wrongTurnPenalty << " credibility; each wrong word costs " << wrongWordPenalty << ".\n"
         << "5. The maximum number of turns is " << maxTurns << "; starting credibility is " << startingCredibility << ".\n"
         << "6. Interview requirements: victim 80, partners 50, PA 35, child 75 credibility.\n"
         << "7. Solve both words, then accuse the correct suspect to win.\n"
         << "8. You lose when credibility reaches zero or turns are exhausted.\n"
         << "============================================\n";
}
void GameEngine::showAbout() const {
    ifstream file("about.txt");
    if (!file) { cout << "about.txt was not found.\n"; return; }
    string line; cout << "\n";
    while (getline(file, line)) cout << line << "\n";
    file.close();
}
void GameEngine::mainMenu() {
    cout << "\n╔════════════════════════════════════════════════════╗\n"
         << "║              THE LOCKER HEIST - MAIN MENU          ║\n"
         << "╠════════════════════════════════════════════════════╣\n"
         << "║  [1] New Game                                      ║\n"
         << "║  [2] View Leader / Score Board                    ║\n"
         << "║  [3] About                                         ║\n"
         << "║  [4] Rules                                         ║\n"
         << "║  [5] Exit                                          ║\n"
         << "╚════════════════════════════════════════════════════╝\nChoice: ";
}
void GameEngine::run() {
    srand(static_cast<unsigned int>(time(NULL)));
    state = MENU;
    while (state != EXIT_GAME) {
        mainMenu();
        try {
            int choice = readChoice(1, 5);
            if (choice == NEW_GAME) prepareNewGame();
            else if (choice == SCORE_BOARD) scores.display();
            else if (choice == ABOUT_GAME) showAbout();
            else if (choice == RULES) showRules();
            else if (choice == EXIT_CHOICE) state = EXIT_GAME;
        } catch (const GameException& error) {
            cout << error.what() << "\n";
        }
    }
    cout << "Thank you for playing The Locker Heist.\n";
}
