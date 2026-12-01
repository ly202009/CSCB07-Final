
#include <exception>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>

#include "GameController.h"

using namespace std;

int main(int argc, char* argv[]) {
    srand(time(nullptr)); // seed rand() so SL, AA and cups are all random and different every game
    //Accept
    //either no arguments or: -load <filename> or -testing
    bool loadGame = false;
    bool testMode = false;
    string filename;
    vector<string> arguments(argv + 1, argv+argc); 

    if (find(arguments.begin(), arguments.end(), "-testing") != arguments.end()){ // Check for -testing
        testMode = true;
    }
    
    auto loadInfoIter = find(arguments.begin(), arguments.end(), "-load");
    if (loadInfoIter != arguments.end()) {
        ++loadInfoIter;
        if (loadInfoIter == arguments.end() || *loadInfoIter == "-testing") {
            cerr << "Usage: scarbopoly [-testing] [-load filename]" << endl;
            return 1;
        }
        loadGame = true;
        filename = *loadInfoIter;
    }

    try {
        GameController game(testMode);
        if(!loadGame){
            game.initNewGame();
        } else if (loadGame && !game.loadState(filename)) { // Failed to load game
            return 1;
        }

        game.runCommandLoop();

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
