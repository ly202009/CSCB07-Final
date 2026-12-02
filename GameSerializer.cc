#include "GameSerializer.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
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
    file << game.players.size() << endl; // numPlayers (including bankrupt ones)
    for(int i = 0; i < static_cast<int>(game.players.size()); i++){
        // Get index of players by order of play from current player
        int currentIndex = (game.currentPlayerIndex + i);
        // If the current player has already rolled, then add one to the index so we pass to the next player's turn in the saved file.
        if(game.hasRolledThisTurn){
            currentIndex += 1;
        }
        currentIndex %= static_cast<int>(game.players.size()); // Force currentIndex within bounds

        Player& p = *game.players[currentIndex];

        if(p.isBankrupt()){ // Save name, token, and position. Money is -1 and everything else should be 0.
            file << p.getName() << " " // Name
                 << p.getToken() << " " // Token char
                 << "0 " // TimsCups
                 << "-1 " // Money
                 << p.getPosition() << " \n"; // Index position
            continue;
        }

        file << p.getName() << " " // Name
             << p.getToken() << " " // Token char
             << p.getRimCups() << " " // TimsCups
             << p.getMoney() << " " // Money
             << p.getPosition() << " "; // Index position

        if(p.getPosition() == 10){ // Player is on TimsLine
            if(!p.isInTimsLine()){
                file << "0"; // Player is not in TimsLine, just on TimsSquare
            }else{
                file << "1 " << p.getTurnsInTimsLine(); // Is between 0 and 2. Cannot be 3 since game forces player to leave Tims.
            }
        }
        file << endl;
    }



    // --- Write property info ---
    vector<OwnableProperty*> properties = game.getBoard().getAllOwnableProperties();
    for(const OwnableProperty* prop : properties){
        file << prop->getName() << " "; // PropertyName
        if(!prop->getOwner()){
            file << "BANK "; // No owner exists
        }else{
            file << prop->getOwner()->getName() << " "; // Owner name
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

    game.players.clear();
    game.currentPlayerIndex = 0;
    game.hasRolledThisTurn = false;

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
    int totalCups = 0;
    int maxCups = 4;
    for(int i = 0; i < numPlayers; i++){
        // Parse info from file
        string name;
        char token;
        int timsCups;
        int money;
        int position;
        bool isBankrupt = false;
        if(!(file >> name >> token >> timsCups >> money >> position)){
            cerr << "Malformed player line in save file.\n";
            return false;
        }
        if(position < 0 || position > 39){
            cerr << name <<"'s position must be between 0-39.\n";
            return false;
        }
        if(name == "BANK"){
            cerr << "No players can be named BANK.\n";
            return false;
        }
        if(position == 30){
            cerr << "Player " << name <<" cannot start on Go To Tims.\n";
            return false;
        }
        if(money < 0 && timsCups > 0){
            cerr << "Player " << name << " cannot be bankrupt and have Tims Cups." << endl;
            return false;
        }
        if(timsCups < 0 ){
            cerr << "Player " << name << " cannot have negative tims cups.\n";
            return false;
        }
        totalCups += timsCups;
        if(totalCups > maxCups){
            cerr << "Maximum of " << maxCups << " are allowed in play.\n";
            return false;
        }

        if(money < 0){ // Set bankrupt player balance to 0
            money = 0;
            isBankrupt = true;
        }

        unique_ptr<Player> p = make_unique<Player>(name, token, money, position, isBankrupt);
        game.rimCupManager->setPlayerCups(*p, timsCups);

        int turnsInTimsLine = 0;
        bool isInTimsLine = false;
        if(position == 10 && !isBankrupt){ // Player is in TimsLine and is not bankrupt, ow their corpse is just on the square for show anyways
            if(!(file >> isInTimsLine)){
                cerr << "Invalid Tims Line flag for " << name << ".\n";
                return false;
            }
            if(isInTimsLine){
                if(!(file >> turnsInTimsLine)){
                    cerr << "Player " << name << " must be in Tims Line for 0-2 turns.\n";
                    return false;
                }
                if(turnsInTimsLine < 0 || turnsInTimsLine > 2){
                    cerr << "Player " << name << " must be in Tims Line for 0-2 turns.\n";
                    return false;
                }
                p->setInTimsLine(isInTimsLine);
                p->setTurnsInTimsLine(turnsInTimsLine);
            }
        }

        game.players.push_back(move(p));
    }


    // Load back property data
    string line;
    while(getline(file, line)){
        istringstream iss(line);
        string propName;
        string propOwner;
        int propImprovements;
        if(!(iss >> propName)){
            continue; // Skip blank lines
        }
        if(!(iss >> propOwner >> propImprovements)){
            cerr << "Malformed property line: " << line << ".\n";
            return false;
        }
        if (propImprovements < -1 || propImprovements > 5) {
            cerr << "Invalid improvement count for " << propName << ".\n";
            return false;
        }
        if(propOwner == "BANK" && propImprovements != 0){
            cerr << "There cannot be improvements or mortgages on an unowned property.\n";
            return false;
        }

        OwnableProperty* prop = &game.board->getProperty(propName);
        if(propOwner != "BANK"){
            if(game.getPlayerByName(propOwner).isBankrupt()){
                cerr << "Player " << propOwner << " is bankrupt and cannot own " << propName << ".\n";
                return false;
            }
            prop->setOwner(game.getPlayerByName(propOwner)); // Owned by propOwner
            game.getPlayerByName(propOwner).addProperty(*prop);
        }else{
            prop->resetOwner(); // This property is owned by bank (AKA no one)
        }
        
        if(propImprovements == -1){ // this property is mortgaged
            prop->setMortgaged(true);
        }else{
            prop->setMortgaged(false);
            CampusBuilding* improvableProp = dynamic_cast<CampusBuilding*>(prop);
            if(improvableProp){ // This is improvable
                improvableProp->setImprovementCount(propImprovements);
            }else if(!improvableProp && propImprovements != 0){
                cerr << "Unimprovable properties such as Athletics Facility or Residence squares cannot have improvements.\n";
                return false;
            }
        }
    }

    for (OwnableProperty* prop : game.board->getAllOwnableProperties()) { // Validate that properties with improvements are part of a monopoly
        if (auto* building = dynamic_cast<CampusBuilding*>(prop)) {
            if (building->getImprovementCount() > 0 &&
                !game.board->isMonopolyOwned(building->getBlock(), *building->getOwner())) {
                cerr << "Property " << building->getName()
                     << " has improvements without a monopoly.\n";
                return false;
            }
        }
    }
    
    game.board->notifyObservers(); // Redraw board
    return true;
}
