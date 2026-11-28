#include "heist.h"

// The driver starts the singleton GameEngine and catches any final game errors.
// All menus, game rules, and object interactions are coordinated by GameEngine.
int main() {
    try {
        GameEngine::getInstance().run();
    } catch (const GameException& error) {
        cout << error.what() << endl;
        return 1;
    } catch (...) {
        cout << "HEIST ERROR: An unexpected error stopped the game." << endl;
        return 1;
    }
    return 0;
}
