#include "CommandInterpreter.h"
#include "GameController.h"
#include "Player.h"
#include "TimsLine.h"
#include "OwnableProperty.h"
#include "Board.h"

#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <cctype>

using namespace std;

//Turns a monopoly block into text for the info command
string blockToText(MonopolyBlock block) {
    switch (block) {
        case MonopolyBlock::Heritage:       return "Heritage";
        case MonopolyBlock::Culture:        return "Culture";
        case MonopolyBlock::Outdoors:       return "Outdoors";
        case MonopolyBlock::Core:           return "Core";
        case MonopolyBlock::Learning:       return "Learning";
        case MonopolyBlock::North:          return "North";
        case MonopolyBlock::Community:      return "Community";
        case MonopolyBlock::Flagship:       return "Flagship";
        case MonopolyBlock::ResidenceBlock: return "Residences";
        case MonopolyBlock::AthleticBlock:  return "Athletic Facilities";
    }
    return "Unknown";
}

//constr
CommandInterpreter::CommandInterpreter(GameController& game)
    : game{game} {}

//Main command loop
void CommandInterpreter::runCommandLoop() {
    string line;

    cout << "\nWelcome to Scarbopoly! (Monopoly but in the hood)\n";
    cout << "Enter a command to begin playing.\n";

    while (!game.checkWinCondition()) {
        //Display whose turn it is before every command prompt
        cout << "\n[" << game.getActivePlayer().getName() << "'s turn] ";
        cout << "(h for help) > ";

        if (!getline(cin, line)) {
            break;
        }

        if (!processCommand(line)) {
            break;
        }
    }

    cout << "Game command loop ended.\n";
}

//Prompt user to choose from valid options
string CommandInterpreter::promptChoice(
    const string& promptMsg,
    const vector<string>& validChoices
) {
    string choice;

    while (true) {
        cout << promptMsg << "\n";

        for (const string& option : validChoices) {
            cout << "  " << option << "\n";
        }

        cout << "> ";

        if (!getline(cin, choice)) {
            return "";
        }

        for (const string& option : validChoices) {
            if (choice == option) {
                return choice;
            }
        }

        cout << "Invalid choice. Please try again.\n";
    }
}


//Process one command
bool CommandInterpreter::processCommand(const string& line) {
    stringstream input{line};

    vector<string> args;
    string word;

    while (input >> word) {
        args.push_back(word);
    }

    //Ignore empty input
    if (args.empty()) {
        return true;
    }

    string command = args[0];

    try {
        // HELP
        if(command == "h" || command == "help"){
            cout << R"(command <argument> option1/option2 - "Command description."
                   roll - "Roll the dice for your turn."
                   next - "Pass to the next player's turn."
                   trade <name> <give item(s)> for <receive item(s)> - "Offer selected player a trad."
                   improve <property> buy/sell - "Buy or sell an improvement to a property."
                   mortgage <property> - "Mortgage a property. You can only mortgage properties with no improvements."
                   unmortgage <property> - "Unmortgage a property. This costs 60% of the original property price."
                   bankrupt - "Declare bankruptcy. Only available if the player is in debt."
                   assets - "Print the current player's assets."
                   all - "Display assets of every player."
                   board - "Prints out the entire board."
                   info <property> - "Print the info associated with an ownable property."
                   save <filename> - "Save the current game state to a file."
                   quit - "Quits game WITHOUT saving."
                   roll <dice1> <dice2> - "Testing mode only command. Allows the player to predetermine dice rolls."
)";
        }
        //ROLL
        else if (command == "roll") {
            if ((args.size() != 1 && (!game.isTestingMode() || args.size() != 3))) { // Check if args is not 1 and either is not testing or args is not 3
                cout << "Usage: roll\n";
                cout << game.isTestingMode() << endl;
                return true;
            }
            if(args.size() == 3 && game.isTestingMode()){
                try{
                    int d1 = stoi(args[1]);
                    int d2 = stoi(args[2]);
                    if(d1 < 0 || d2 < 0){
                        throw invalid_argument("Dice rolls cannot be negative numbers.");
                    }
                }catch(...){
                    cout << "Usage: roll <dice1> <dice2>\nMust be a non-negative integer.\n";
                }
                game.executeRoll(stoi(args[1]), stoi(args[2]), true);
            }else{
                game.executeRoll(0, 0, false); // Regular roll
            }
        }

        //NEXT
        else if (command == "next") {
            if (args.size() != 1) {
                cout << "Usage: next\n";
                return true;
            }

            game.nextTurn();
        }


        //TRADE
        else if (command == "trade") {
            //Expected format:
            //trade <name> <give items> for <receive items>
            //Example: trade Bob IC, IA for HL, 300

            if (args.size() < 5) {
                cout << "Usage: trade <name> <give items> for <receive items>\n";
                return true;
            }

            string targetName = args[1];

            //Find the "for" separator.
            auto separator = find(args.begin() + 2, args.end(), "for");

            if (separator == args.end() ||
                separator == args.begin() + 2 ||
                separator == args.end() - 1) {
                cout << "Usage: trade <name> <give items> for <receive items>\n";
                return true;
            }

            //Build the complete give offer
            string give;

            for (auto it = args.begin() + 2; it != separator; ++it) {
                if (!give.empty()) {
                    give += " ";
                }

                give += *it;
            }

            //Build the complete receive offer
            string receive;

            for (auto it = separator + 1; it != args.end(); ++it) {
                if (!receive.empty()) {
                    receive += " ";
                }

                receive += *it;
            }

            //Reject multiple "for" separators
            if (find(separator + 1, args.end(), "for") != args.end()) {
                cout << "Invalid trade: use only one 'for' separator.\n";
                return true;
            }

            //Check if the target player exists
            if (!game.hasPlayer(targetName)) {
                cout << "Player not found: " << targetName << "\n";
                return true;
            }

            Player& currentPlayer = game.getActivePlayer();
            Player& targetPlayer = game.getPlayerByName(targetName);

            if (&currentPlayer == &targetPlayer) {
                cout << "You cannot trade with yourself.\n";
                return true;
            }

            if (currentPlayer.isBankrupt() || targetPlayer.isBankrupt()) {
                cout << "Bankrupt players cannot trade.\n";
                return true;
            }

            //Display everyone's assets before the trade
            cout << "\n--- Assets before trade ---\n";
            game.printAssets(true);

            //Display the proposed trade
            cout << "\n" << currentPlayer.getName() << " offers "
                 << give << " to " << targetPlayer.getName()
                 << " in exchange for " << receive << ".\n";

            // Ask the other player whether they accept.
            string response = promptChoice(
                targetPlayer.getName() + ", do you accept this trade?",
                {"accept", "reject"}
            );

            if (response == "accept") {
                if (game.tryTrade(currentPlayer, targetPlayer, give, receive)) {
                    cout << "\nTrade completed successfully.\n";

                    cout << currentPlayer.getName() << " gives "
                         << give << " and receives " << receive << ".\n";

                    cout << targetPlayer.getName() << " gives "
                         << receive << " and receives " << give << ".\n";

                    // Display everyone's updated assets.
                    cout << "\n--- Assets after trade ---\n";
                    game.printAssets(true);
                } else {
                    cout << "Trade could not be completed. Check the offered assets.\n";
                }
            } else if (response == "reject") {
                cout << "Trade rejected.\n";
            } else {
                cout << "Trade cancelled.\n";
            }
        }


        //IMPROVE
        else if (command == "improve") {
            if (args.size() < 3) {
                cout << "Usage: improve <property> buy/sell\n";
                return true;
            }

            string action = args.back();

            // Combine everything between "improve" and "buy/sell"
            string propertyName;

            for (size_t i = 1; i < args.size() - 1; ++i) {
                if (!propertyName.empty()) {
                    propertyName += " ";
                }

                propertyName += args[i];
            }

            if (action != "buy" && action != "sell") {
                cout << "Improvement action must be buy or sell.\n";
                return true;
            }

            bool isBuy = (action == "buy");

            if (game.improveProperty(propertyName, isBuy)) {
                cout << "Improvement action successful.\n";
            } else {
                cout << "Could not complete improvement action.\n";
            }
        }

        //MORTGAGE
        else if (command == "mortgage") {
            if (args.size() < 2) {
                cout << "Usage: mortgage <property>\n";
                return true;
            }

            string propertyName;

            for (size_t i = 1; i < args.size(); ++i) {
                if (!propertyName.empty()) {
                    propertyName += " ";
                }

                propertyName += args[i];
            }

            if (game.mortgageProperty(propertyName, true)) {
                cout << "Property successfully mortgaged.\n";
            } else {
                cout << "Could not mortgage this property.\n";
            }
        }

        //UNMORTGAGE
        else if (command == "unmortgage") {
            if (args.size() < 2) {
                cout << "Usage: unmortgage <property>\n";
                return true;
            }

            string propertyName;

            for (size_t i = 1; i < args.size(); ++i) {
                if (!propertyName.empty()) {
                    propertyName += " ";
                }

                propertyName += args[i];
            }

            if (game.mortgageProperty(propertyName, false)) {
                cout << "Property successfully unmortgaged.\n";
            } else {
                cout << "Could not unmortgage this property.\n";
            }
        }

        //BANKRUPTCY
        else if (command == "bankrupt") {
            if (args.size() != 1) {
                cout << "Usage: bankrupt\n";
                return true;
            }

            game.declareBankruptcy();
        }

        //ASSETS
        else if (command == "assets") {
            if (args.size() != 1) {
                cout << "Usage: assets\n";
                return true;
            }

            game.printAssets(false);
        }

        //ALL
        else if (command == "all") {
            if (args.size() != 1) {
                cout << "Usage: all\n";
                return true;
            }

            game.printAssets(true);
        }

        // BOARD
        else if (command == "board"){
            if(args.size() != 1){
                cout << "Usage: board\n";
                return true;
            }
            game.printBoard();
        }

        // INFO
        else if (command == "info"){
            if(args.size() != 2){
                cout << "Usage: info <property>\n";
                return true;
            }
            if(game.getBoard().hasProperty(args[1])){
                OwnableProperty& prop = game.getBoard().getProperty(args[1]);
                cout << "Property: " << args[1] << '\n'
                     << "Owned By: " << (prop.getOwner() ? prop.getOwner()->getName() : "No one") << '\n'
                     << "Monopoly Block: " << blockToText(prop.getBlock()) << '\n'    
                     << "Purchase Cost: $" << prop.getPurchaseCost() << '\n'
                     << "Improvements: " << prop.getImprovementCount() << '\n'
                     << "Minimum Tuition: $" << prop.calculateTuition(2, game.getBoard()) << '\n'
                     << "This property is " << (prop.isMortgaged() ? "mortgaged." : "unmortgaged.") << endl;
            }else{
                cout << "Property " << args[1] << " cannot be found.\n";
                return true;
            }
        }

        //SAVE
        else if (command == "save") {
            if (args.size() != 2) {
                cout << "Usage: save <filename>\n";
                return true;
            }

            game.saveState(args[1]);
            cout << "Game saved.\n";
        }

        //QUIT
        else if (command == "quit") {
            cout << "Exiting Scarbopoly.\n";
            return false;
        }

        //UNKNOWN COMMAND
        else {
            cout << "Unknown command: " << command << "\n";
            cout << "Please enter a valid command.\n";
        }
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << "\n";
    }

    return true;
}
