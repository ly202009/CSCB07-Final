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
        return false;
    }

    ofstream file{filename};

    if (!file.is_open()) {
        return false;
    }

    //save format identifier and version
    file << "SCARBOPOLY_SAVE 1\n";

    //save general game state
    file << "GAME\n";

    file << game.currentPlayerIndex << " "
         << game.hasRolledThisTurn << " "
         << game.testingMode << " "
         << game.inTuitionDecision << " "
         << game.inDebtState << " "
         << game.amountOwed << "\n";

    //save debt participants
    string debtorName = "";
    string creditorName = "";

    if (game.playerInDebt != nullptr) {
        debtorName = game.playerInDebt->getName();
    }

    if (game.creditorPlayer != nullptr) {
        creditorName = game.creditorPlayer->getName();
    }

    file << quoted(debtorName) << "\n";
    file << quoted(creditorName) << "\n";

    //save dice information
    file << "DICE\n";

    file << game.dice->getDie1() << " "
         << game.dice->getDie2() << " "
         << game.dice->getDoublesStreak() << "\n";

    //save players
    file << "PLAYERS\n";
    file << game.players.size() << "\n";

    for (const auto& player : game.players) {
        file << quoted(player->getName()) << " "
             << player->getToken() << " "
             << player->getMoney() << " "
             << player->getPosition() << " "
             << player->isInTimsLine() << " "
             << player->getTurnsInTimsLine() << " "
             << player->getRimCups() << " "
             << player->isBankrupt() << "\n";
    }

    //save properties
    vector<OwnableProperty*> properties =
        game.board->getAllOwnableProperties();

    file << "PROPERTIES\n";
    file << properties.size() << "\n";

    for (OwnableProperty* property : properties) {
        string ownerName = "";

        if (property->getOwner() != nullptr) {
            ownerName = property->getOwner()->getName();
        }

        file << quoted(property->getName()) << " "
             << quoted(ownerName) << " "
             << property->isMortgaged() << " "
             << property->getImprovementCount() << "\n";
    }

    file << "END\n";

    return file.good();
}



//--LOAD GAME--
bool GameSerializer::load(
    GameController& game,
    const string& filename
) {
    //check if game has been initialized.
    if (!game.board || !game.dice || !game.rimCupManager) {
        cerr << "Game was not initialized.";
        return false;
    }

    ifstream file{filename};

    if (!file.is_open()) {
        cerr << "File " << filename << " was not found.";
        return false;
    }

    //1. READ AND VALIDATE THE FILE HEADER
    string header;
    int version;

    if (!(file >> header >> version)) {
        return false;
    }

    if (header != "SCARBOPOLY_SAVE" || version != 1) {
        return false;
    }


    //2. READ GENERAL GAME STATE
    string section;

    if (!(file >> section) || section != "GAME") {
        return false;
    }

    int savedCurrentPlayer;
    int savedRolled;
    int savedTesting;
    int savedTuition;
    int savedDebt;
    int savedAmountOwed;

    if (!(file >> savedCurrentPlayer
               >> savedRolled
               >> savedTesting
               >> savedTuition
               >> savedDebt
               >> savedAmountOwed)) {
        return false;
    }

    if (savedRolled < 0 || savedRolled > 1 ||
        savedTesting < 0 || savedTesting > 1 ||
        savedTuition < 0 || savedTuition > 1 ||
        savedDebt < 0 || savedDebt > 1 ||
        savedAmountOwed < 0) {
        return false;
    }

    string debtorName;
    string creditorName;

    if (!(file >> quoted(debtorName))) {
        return false;
    }

    if (!(file >> quoted(creditorName))) {
        return false;
    }

    //3. READ DICE INFORMATION
    if (!(file >> section) || section != "DICE") {
        return false;
    }

    int die1;
    int die2;
    int doublesStreak;

    if (!(file >> die1 >> die2 >> doublesStreak)) {
        return false;
    }

    if (die1 < 1 || die1 > 6 || die2 < 1 || die2 > 6 || doublesStreak < 0 || doublesStreak > 2) {
        return false;
    }

    //4. READ PLAYER INFORMATION
    if (!(file >> section) || section != "PLAYERS") {
        return false;
    }

    int playerCount;

    if (!(file >> playerCount) || playerCount < 2 || playerCount > 8) {
        return false;
    }

    vector<SavedPlayer> savedPlayers;

    unordered_set<string> playerNames;
    unordered_set<char> playerTokens;

    for (int i = 0; i < playerCount; ++i) {
        SavedPlayer player{};

        int inTims;
        int bankrupt;

        if (!(file >> quoted(player.name)
                   >> player.token
                   >> player.money
                   >> player.position
                   >> inTims
                   >> player.turnsInTimsLine
                   >> player.rimCups
                   >> bankrupt)) {
            return false;
        }

        //validate player information
        if (player.name.empty() ||
            playerNames.count(player.name) > 0 ||
            playerTokens.count(player.token) > 0 ||
            player.money < 0 ||
            player.position < 0 || player.position >= 40 ||
            inTims < 0 || inTims > 1 ||
            player.turnsInTimsLine < 0 ||
            player.rimCups < 0 ||
            bankrupt < 0 || bankrupt > 1) {
            return false;
        }

        if (!inTims && player.turnsInTimsLine != 0) {
            return false;
        }

        player.inTimsLine = (inTims == 1);
        player.bankrupt = (bankrupt == 1);

        playerNames.insert(player.name);
        playerTokens.insert(player.token);

        savedPlayers.push_back(player);
    }

    if (savedCurrentPlayer < 0 ||
        savedCurrentPlayer >= playerCount) {
        return false;
    }

    //5. READ PROPERTY INFORMATION
    if (!(file >> section) || section != "PROPERTIES") {
        return false;
    }

    int propertyCount;

    if (!(file >> propertyCount)) {
        return false;
    }

    vector<SavedProperty> savedProperties;
    unordered_set<string> propertyNames;

    vector<OwnableProperty*> boardProperties = game.board->getAllOwnableProperties();

    //save file must contain every property on the board
    if (propertyCount != static_cast<int>(boardProperties.size())) {
        return false;
    }

    for (int i = 0; i < propertyCount; ++i) {
        SavedProperty property{};

        int mortgaged;

        if (!(file >> quoted(property.name)
                   >> quoted(property.ownerName)
                   >> mortgaged
                   >> property.improvements)) {
            return false;
        }

        if (!game.board->hasProperty(property.name) ||
            propertyNames.count(property.name) > 0 ||
            mortgaged < 0 || mortgaged > 1 ||
            property.improvements < 0 ||
            property.improvements > 5) {
            return false;
        }

        //check that the saved owner exists
        if (!property.ownerName.empty() && playerNames.count(property.ownerName) == 0) {
            return false;
        }

        OwnableProperty& boardProperty = game.board->getProperty(property.name);

        //only academic buildings can have improvements
        CampusBuilding* building = dynamic_cast<CampusBuilding*>(&boardProperty);

        if (building == nullptr && property.improvements != 0) {
            return false;
        }

        if (building != nullptr && property.mortgaged &&
            property.improvements != 0) {
            return false;
        }

        // An unowned property cannot have improvements.
        if (property.ownerName.empty() &&
            property.improvements != 0) {
            return false;
        }

        property.mortgaged = (mortgaged == 1);

        propertyNames.insert(property.name);
        savedProperties.push_back(property);
    }

    if (!(file >> section) || section != "END") {
        return false;
    }

    // Check debt information before changing the game.
    if (savedDebt == 1) {
        if (debtorName.empty() || playerNames.count(debtorName) == 0 ||
            savedAmountOwed <= 0) {
            return false;
        }

        if (!creditorName.empty() && playerNames.count(creditorName) == 0) {
            return false;
        }
    } else if (!debtorName.empty() || !creditorName.empty() || savedAmountOwed != 0) {
        return false;
    }

    //6. RESTORE PLAYERS
    //clear old property ownership references first
    for (OwnableProperty* property : boardProperties) {
        if (property->getOwner() != nullptr) {
            property->getOwner()->removeProperty(*property);
        }

        property->resetOwner();
        property->setMortgaged(false);
    }

    //reset the old cup counts before replacing players
    for (const auto& player : game.players) {
        game.rimCupManager->setPlayerCups(*player, 0);
    }

    //clear the existing players but keep the vector itself
    game.players.clear();

    for (const SavedPlayer& saved : savedPlayers) {
        auto player = make_unique<Player>(
            saved.name,
            saved.token,
            saved.money,
            saved.position,
            saved.bankrupt
        );

        player->setInTimsLine(saved.inTimsLine);
        player->setTurnsInTimsLine(saved.turnsInTimsLine);
        // player->setBankrupt(saved.bankrupt); // Removed since player has no bankrupt setter
        // We also do not want a bankrupt setter since that would break down encapsulation

        //restore the players cups through the cup manager
        game.rimCupManager->setPlayerCups(*player,saved.rimCups);

        game.players.push_back(std::move(player));
    }


    //7. RESTORE PROPERTY OWNERSHIP
    for (const SavedProperty& saved : savedProperties) {
        OwnableProperty& property = game.board->getProperty(saved.name);
        property.setMortgaged(saved.mortgaged);

        if (!saved.ownerName.empty()) {
            Player& owner = game.getPlayerByName(saved.ownerName);

            property.setOwner(owner);
            owner.addProperty(property);
        }

        CampusBuilding* building = dynamic_cast<CampusBuilding*>(&property);

        if (building != nullptr) {
            building->setImprovementCount(saved.improvements);
        }
    }


    //8. RESTORE DICE AND TURN INFORMATION
    game.dice->setState(die1, die2, doublesStreak);

    game.currentPlayerIndex = savedCurrentPlayer;
    game.hasRolledThisTurn = (savedRolled == 1);
    game.testingMode = (savedTesting == 1);
    game.inTuitionDecision = (savedTuition == 1);
    game.inDebtState = (savedDebt == 1);


    //9. RESTORE DEBT INFORMATION
    game.playerInDebt = nullptr;
    game.creditorPlayer = nullptr;
    game.amountOwed = savedAmountOwed;

    if (game.inDebtState) {
        game.playerInDebt = &game.getPlayerByName(debtorName);

        if (!creditorName.empty()) {
            game.creditorPlayer =
                &game.getPlayerByName(creditorName);
        }
    }

    return true;
}
