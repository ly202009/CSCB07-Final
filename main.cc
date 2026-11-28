
#include <exception>
#include <iostream>
#include <string>

#include "GameController.h"

using namespace std;

int main(int argc, char* argv[]) {
    //Accept
    //either no arguments or: -load <filename>
    bool loadGame = false;
    string filename;

    if (argc == 1) {
        //Start a new game.
    }
    else if (argc == 3 && string(argv[1]) == "-load") {
        loadGame = true;
        filename = argv[2];
    }
    else {
        cerr << "Usage: scarbopoly [-load filename]" << endl;
        return 1;
    }

    try {
        GameController game;
        game.initNewGame();

        if (loadGame && !game.loadState(filename)) {
            return 1;
        }

        game.runCommandLoop();

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
