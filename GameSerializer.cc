#include "GameSerializer.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>

#include "GameController.h"
#include "Player.h"
#include "Board.h"
#include "Dice.h"
#include "RimCupManager.h"
#include "OwnableProperty.h"
#include "CampusBuilding.h"

using namespace std;

//temporary info when reading save file
struct SavedPlayer {
    string name;
    char token;
    int money;
    int position;
    bool inTimsLine;
    int turnsInTimsLine;
    int rimCups;
    bool bankrupt;
};

struct SavedProperty {
    string name;
    string ownerName;
    bool mortgaged;
    int improvements;
};


//--SAVE GAME--
bool GameSerializer::save(
    const GameController& game,
    const string& filename
) {
    //check if game has been initialized
    if (!game.board || !game.dice || !game.rimCupManager) {
        cerr << "Game not initialized.\n";
        return false;
    }

    ofstream file{filename};

    if (!file.is_open()) {
        cerr << "Failed to write to " << filename << ".\n";
        return false;
    }

    // --- Write players info ---
    file << game.getActivePlayersList().size() << endl; // numPlayers (only active ones)
    for(int i = 0; i < static_cast<int>(game.players.size()); i++){
        // Get index of players by order of play from current player
        int currentIndex = (game.currentPlayerIndex + i )% static_cast<int>(game.players.size());
        // If the current player has already rolled, then add one to the index so we pass to the next player's turn in the saved file.
        if(game.hasRolledThisTurn){
            currentIndex += 1;
        }
        Player& p = *game.players[currentIndex];
        if(p.isBankrupt()){ // Skip any players that are bankrupt
            continue;
        }
        file << p.getName() << " " // Name
             << p.getToken() << " " // Token char
             << p.getRimCups() << " " // TimsCups
             << p.getMoney() << " " // Money
             << p.getPosition() << " "; // Index position

        if(p.getPosition() == 10){ // Player is on TimsLine
            if(!p.isInTimsLine()){
                file << "0\n"; // Player is not in TimsLine, just on TimsSquare
            }else{
                file << "1 " << p.getTurnsInTimsLine(); // Is between 0 and 2. Cannot be 3 since game forces player to leave Tims.
            }
        }
    }



    // --- Write property info ---
    vector<OwnableProperty*> properties = game.getBoard().getAllOwnableProperties();
    for(const OwnableProperty* prop : properties){
        file << prop->getName() << " "; // PropertyName
        if(!prop->getOwner()){
            file << "BANK "; // No owner exists
        }else{
            file << prop->getOwner() << " "; // Owner name
        }
        if(prop->isMortgaged()){
            file << "-1\n"; // Is mortgaged is indicated with -1
        }else{
            file << prop->getImprovementCount() << endl; // improvements
        }
    }

    return file.good();
}



//--LOAD GAME--
bool GameSerializer::load(
    GameController& game,
    const string& filename
) {
    //check if game has been initialized.
    if (!game.board || !game.dice || !game.rimCupManager) {
        cerr << "Game was not initialized.\n";
        return false;
    }

    ifstream file{filename};

    if (!file.is_open()) {
        cerr << "File " << filename << " was not found.\n";
        return false;
    }

    // Load back player data
    int numPlayers = 0;
    file >> numPlayers;
    if(numPlayers > 8 || numPlayers < 2){
        cerr << numPlayers << " is an invalid number of players. Must have between 2 and 8.\n";
        return false;
    }
    for(int i = 0; i < numPlayers; i++){
        // Parse info from file
        string name;
        char token;
        int timsCups;
        int money;
        int position;
        file >> name >> token >> timsCups >> money >> position;
        position %= 40; // Force position to go from 0-39
        if(name == "BANK"){
            cerr << "No players can be named BANK.\n";
        }
        if(position == 30){
            cerr << "Player " << name <<" cannot start on Go To Tims.\n";
        }
        if(money < 0){
            cerr << "Player " << name << " cannot have a negative balance of " << money << endl;
        }

        unique_ptr<Player> p = make_unique<Player>(name, token, money, position);
        game.players.push_back(move(p));

        int turnsInTimsLine = 0;
        bool isInTimsLine = false;
        if(position == 10){ // Player is in TimsLine
            file >> isInTimsLine;
            if(isInTimsLine){
                file >> turnsInTimsLine;
                p->setInTimsLine(isInTimsLine);
                p->setTurnsInTimsLine(turnsInTimsLine);
            }
        }
    }


    // Load back property data
    string line;
    while(getline(file, line)){
        istringstream iss(line);
        string propName;
        string propOwner;
        int propImprovements;
        iss >> propName >> propOwner >> propImprovements;
        OwnableProperty* prop = &game.board->getProperty(propName);
        if(propOwner != "BANK"){
            prop->setOwner(game.getPlayerByName(propOwner)); // Owned by propOwner
        }else{
            prop->resetOwner(); // This property is owned by bank (AKA no one)
        }
        
        if(propImprovements == -1){ // this property is mortgaged
            prop->setMortgaged(true);
        }else{
            prop->setMortgaged(false);
            if(CampusBuilding* improvableProp = dynamic_cast<CampusBuilding*>(prop)){ // This is improvable
                improvableProp->setImprovementCount(propImprovements);
            }
        }
    }
    return true;
}
