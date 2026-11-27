#ifndef COMMANDINTERPRETER_H
#define COMMANDINTERPRETER_H

#include <string>
#include <vector>

class GameController;

class CommandInterpreter {
    GameController& game;

public:
    explicit CommandInterpreter(GameController& game);

    //Runs the command loop until the user exits or input ends
    void runCommandLoop();

    //processes one command
    //Returns false when the command loop should stop
    bool processCommand(const std::string& line);

    //Prompts the user to choose from a list of valid options
    std::string promptChoice(
        const std::string& promptMsg,
        const std::vector<std::string>& validChoices
    );
};

#endif
