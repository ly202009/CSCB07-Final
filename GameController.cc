#include <iostream>
#include <stdexcept>
#include <string>
#include <limits>

#include "GameController.h"
#include "Player.h"
#include "Board.h"
#include "TextDisplay.h"
#include "Dice.h"
#include "RimCupManager.h"
#include "AuctionManager.h"
#include "GameSerializer.h"
#include "OwnableProperty.h"
#include "CommandInterpreter.h"
#include "CampusBuilding.h"

using namespace std;

//--Constructor--
GameController::GameController()
    : currentPlayerIndex{0},
      hasRolledThisTurn{false},
      testingMode{false},
      inTuitionDecision{false},
      inDebtState{false},
      playerInDebt{nullptr},
      creditorPlayer{nullptr},
      amountOwed{0} {
}

//--Destructor--
GameController::~GameController() = default;


//--GAME INITIALIZATION--
void GameController::initNewGame() {
    commandInterpreter = make_unique<CommandInterpreter>(*this);
    rimCupManager = make_unique<RimCupManager>();

    board = make_unique<Board>(*rimCupManager);

    dice = make_unique<Dice>();

    //dummies
    players.push_back(make_unique<Player>("Alice", 'G'));
    players.push_back(make_unique<Player>("Bob", 'B'));

    display = make_unique<TextDisplay>(*board, players);
    board->attach(*display);

    //AuctionManager
    serializer = make_unique<GameSerializer>();

    currentPlayerIndex = 0;
    hasRolledThisTurn = false;
    testingMode = false;
    inTuitionDecision = false;
    inDebtState = false;
    playerInDebt = nullptr;
    creditorPlayer = nullptr;
    amountOwed = 0;
}

//helper for checkign if string is +integer
bool parseMoneyAmount(const string& text, int& amount) {
    try {
        size_t pos;
        amount = stoi(text, &pos);

        // Make sure the entire string was converted.
        if (pos != text.length() || amount <= 0) {
            return false;
        }

        return true;
    }
    catch (...) {
        return false;
    }
}

//--TURN MANAGEMENT--
void GameController::executeRoll(int d1, int d2, bool isTestingRoll) {
    //check whether game components exist
    if (!board || !dice) {
        throw runtime_error("Board has not been initialized.");
    }

    //check if player is allowed to roll
    if (inDebtState || inTuitionDecision) {
        throw runtime_error("cannot roll, resolving other action");
    }

    if (hasRolledThisTurn) {
        throw runtime_error("You have already rolled this turn");
    }
    Player& player = getActivePlayer();

    if (player.isBankrupt()) {
        throw runtime_error("Bankrupt players can't roll");
    }

    //temp -> timsline not handled yet
    if (player.isInTimsLine()) {
        throw runtime_error("tims line roll handling not yet implemented");
    }

    //<<ROLL DICE>>
    int total;

    if (isTestingRoll) {
        if (!testingMode) {
            throw runtime_error("Testing mode not enabled");
        }

        total = dice->rollTesting(d1,d2);
    }
    else {
        total = dice->roll();
    }

    //check for doubles
    bool doubles = dice->isDoubles();

    //3 consec. doubles sends player to tims line
    if (doubles && dice->getDoublesStreak() == 3) {

        player.setInTimsLine(true);
        player.setTurnsInTimsLine(0);

        board->sendPlayerTo(player, 10, false);

        dice->resetStreak();
        hasRolledThisTurn = true;

        return;
    }

    //Move player
    board->movePlayer(player, total);
    board->getSquare(player.getPosition()).landOn(player, *this);

    //Check if player can roll again
    if (player.isInTimsLine() || inDebtState || inTuitionDecision) {
        hasRolledThisTurn = true;
    } else if (doubles) {
        hasRolledThisTurn = false;
    } else {
        //Normal roll ends the player turn
        hasRolledThisTurn = true;
    }
}

//move to next player that isn't bankrupt
void GameController::nextTurn() {
    //checking if player exists
    if (players.empty()) {
        throw runtime_error("No players available.");
    }
    //player counter (don't want infinite loop if everyone is bankrupt)
    int checked = 0;
    //move player
    do {
        //0 = p1, 1 = p2, 2 = p3, 3 = p4
        currentPlayerIndex = (currentPlayerIndex + 1) % players.size();
    }
    checked++;
    //skipping bankrupt players
    while (players[currentPlayerIndex]->isBankrupt()
        && checked < static_cast<int>(players.size()));
    //Reset turn for next player
    hasRolledThisTurn = false;

    //checking if we've checked all players without finding active one
    if (checked == static_cast<int>(players.size()) &&
        players[currentPlayerIndex]->isBankrupt()) {
        checkWinCondition();
    }
}

string GameController::promptChoice(
    const string& prompt,
    const vector<string>& choices
) {
    if (!commandInterpreter) {
        throw runtime_error("CommandInterpreter has not been initialized.");
    }

    return commandInterpreter->promptChoice(prompt, choices);
}


//--PROPERTY MANAGEMENT--
bool GameController::improveProperty(
    const string& propertyName,
    bool isBuy
) {

    if (!board) {
        return false;
    }
    //Check whether property exists
    if (!board->hasProperty(propertyName)) {
        return false;
    }
    Player& player = getActivePlayer();

    OwnableProperty& property = board->getProperty(propertyName);
    MonopolyBlock block = property.getBlock();

    if (property.getOwner() != &player) {
        return false;
    }

    if (property.isMortgaged()) {
        return false;
    }

    if (block == MonopolyBlock::ResidenceBlock ||
        block == MonopolyBlock::AthleticBlock) {
        return false;
    }
    if (!board->isMonopolyOwned(block, player)) {
        return false;
    }

    //Convert OwnableProperty into CampusBuilding.
    CampusBuilding* building = dynamic_cast<CampusBuilding*>(&property);

    if (building == nullptr) {
        return false;
    }

    //Buy or sell an improvement.
    if (isBuy) {
        return building->buyImprovements(*board);
    }

    return building->sellImprovements(*board);
}

bool GameController::mortgageProperty(
    const string& propertyName,
    bool isMortgage
) {
    //check if board exists
    if (!board) {
        return false;
    }
    //check if property exists
    if (!board->hasProperty(propertyName)) {
        return false;
    }

    Player& player = getActivePlayer();

    //Find property
    OwnableProperty& property = board->getProperty(propertyName);

    if (property.getOwner() != &player) {
        return false;
    }

    //Mortgage the property
    if (isMortgage) {
        return property.mortgage();
    }
    return property.unmortgage(false);
}


//--TRADING--
bool GameController::tryTrade(
    Player& from,
    Player& to,
    const string& giveStr,
    const string& receiveStr
) {
    //Validate the trade
    if (!validateTradeTerms(from, to, giveStr, receiveStr)) {
        cout << "Trade rejected: invalid trade terms.\n";
        return false;
    }

    int giveAmount = 0;
    int receiveAmount = 0;

    bool giveIsMoney = parseMoneyAmount(giveStr, giveAmount);
    bool receiveIsMoney = parseMoneyAmount(receiveStr, receiveAmount);

    //identify properties being exchanged
    OwnableProperty* propertyFrom = nullptr;
    OwnableProperty* propertyTo = nullptr;

    if (!giveIsMoney) {
        propertyFrom = &board->getProperty(giveStr);
    }

    if (!receiveIsMoney) {
        propertyTo = &board->getProperty(receiveStr);
    }

    //Transfer money
    if (giveIsMoney) {
        from.pay(giveAmount, to);
    }

    if (receiveIsMoney) {
        to.pay(receiveAmount, from);
    }

    //Transfer properties
    int feeOwedByFrom = 0;
    int feeOwedByTo = 0;

    if (propertyFrom != nullptr) {
        from.removeProperty(*propertyFrom);
        propertyFrom->setOwner(to);
        to.addProperty(*propertyFrom);

        // 'to' receives this property, so 'to' pays the fee.
        if (propertyFrom->isMortgaged()) {
            feeOwedByTo += propertyFrom->getPurchaseCost() / 10;
        }
    }

    if (propertyTo != nullptr) {
        to.removeProperty(*propertyTo);
        propertyTo->setOwner(from);
        from.addProperty(*propertyTo);

        //'from' pays the property fee
        if (propertyTo->isMortgaged()) {
            feeOwedByFrom += propertyTo->getPurchaseCost() / 10;
        }
    }

    //Charge mortgage transfer fees.
    if (feeOwedByFrom > 0 && !from.payBank(feeOwedByFrom)) {
        enterBankDebtLoop(from, feeOwedByFrom);
    }

    if (feeOwedByTo > 0 && !to.payBank(feeOwedByTo)) {
        enterBankDebtLoop(to, feeOwedByTo);
    }

    cout << "Trade completed between "
         << from.getName() << " and "
         << to.getName() << ".\n";

    return true;
}

bool GameController::validateTradeTerms(
    Player& from,
    Player& to,
    const string& giveStr,
    const string& receiveStr
) {

    if (!board) {
        return false;
    }

    //players cannot trade with themselves or bankrupt players
    if (&from == &to || from.isBankrupt() || to.isBankrupt()) {
        return false;
    }

    int giveAmount = 0;
    int receiveAmount = 0;

    //checkif each side represents +money
    bool giveIsMoney = parseMoneyAmount(giveStr, giveAmount);
    bool receiveIsMoney = parseMoneyAmount(receiveStr, receiveAmount);

    //Both sides must be valid money amounts/existing properties
    if (!giveIsMoney && !board->hasProperty(giveStr)) {
        return false;
    }

    if (!receiveIsMoney && !board->hasProperty(receiveStr)) {
        return false;
    }

    //can't trade straight cash
    if (giveIsMoney && receiveIsMoney) {
        return false;
    }

    //Check that the receiving player can afford the money being offered.
    if (receiveIsMoney && !to.canAfford(receiveAmount)) {
        return false;
    }

    //Validate the property being offered by player "from"
    if (!giveIsMoney) {
        OwnableProperty& property = board->getProperty(giveStr);

        //offering player must own the property.
        if (property.getOwner() != &from) {
            return false;
        }

        //property in its monopoly can have improvements.
        if (board->hasMonopolyImprovements(property.getBlock())) {
            return false;
        }
    }

    //Validate the property being offered by player "to"
    if (!receiveIsMoney) {
        OwnableProperty& property = board->getProperty(receiveStr);

        //The receiving player must own the property being offered.
        if (property.getOwner() != &to) {
            return false;
        }

        //No property in its monopoly can have improvements.
        if (board->hasMonopolyImprovements(property.getBlock())) {
            return false;
        }
    }

    return true;
}


//--DEBT AND BANKRUPTCY--
void GameController::enterDebtLoop(
    Player& debtor,
    Player& creditor,
    int debt
) {
    if (debt <= 0) return;

    inDebtState = true;
    playerInDebt = &debtor;
    creditorPlayer = &creditor;
    amountOwed = debt;

    //make sure debtor isn't bankrupt and has less money than amount owed
    while (debtor.getMoney() < amountOwed && !debtor.isBankrupt()) {
        //debt message
        cout << debtor.getName() << " owes "
             << creditor.getName() << " $" << amountOwed << ".\n";

        cout << "Current money: $" << debtor.getMoney() << "\n";

        string choice = promptChoice(
            "How would you like to resolve your debt?",
            {"mortgage", "sell improvements", "trade", "bankrupt"}
        );

        if (choice == "mortgage") {
            //TODO: Let the player select a property to mortgage.
        }
        else if (choice == "sell improvements") {
            //TODO: Let the player select a building and sell improvements.
        }
        else if (choice == "trade") {
            //TODO: Let the player arrange a trade with another player.
        }
        else if (choice == "bankrupt") {
            declareBankruptcy();
            return;
        }
    }

    //Player has enough money to pay the creditor.
    if (!debtor.isBankrupt()) {
        if (debtor.pay(amountOwed, creditor)) {
            cout << debtor.getName() << " paid $"
                 << amountOwed << " to "
                 << creditor.getName() << ".\n";
        }
    }

    inDebtState = false;
    playerInDebt = nullptr;
    creditorPlayer = nullptr;
    amountOwed = 0;
}

void GameController::enterBankDebtLoop(
    Player& debtor,
    int debt
) {
    if (debt <= 0) return;

    inDebtState = true;
    playerInDebt = &debtor;
    creditorPlayer = nullptr;
    amountOwed = debt;
    //make sure player isn't bankrupt and has less money than owed
    while (debtor.getMoney() < amountOwed && !debtor.isBankrupt()) {

        cout << debtor.getName() << " owes the Bank $"
             << amountOwed << ".\n";

        cout << "Current money: $" << debtor.getMoney() << "\n";

        string choice = promptChoice(
            "How would you like to resolve your debt?",
            {"mortgage", "sell improvements", "trade", "bankrupt"}
        );

        if (choice == "mortgage") {
            // TODO: Let the player select a property to mortgage.
        }
        else if (choice == "sell improvements") {
            // TODO: Let the player select a building and sell improvements.
        }
        else if (choice == "trade") {
            // TODO: Let the player arrange a trade with another player.
        }
        else if (choice == "bankrupt") {
            declareBankruptcy();
            return;
        }
    }

    //player has enough money to pay the Bank.
    if (!debtor.isBankrupt()) {
        if (debtor.payBank(amountOwed)) {
            cout << debtor.getName() << " paid $"
                 << amountOwed << " to the Bank.\n";
        }
    }

    inDebtState = false;
    playerInDebt = nullptr;
    creditorPlayer = nullptr;
    amountOwed = 0;
}

void GameController::declareBankruptcy() {
    if (playerInDebt == nullptr) {
        return;
    }

    Player* bankruptPlayer = playerInDebt;
    Player* creditor = creditorPlayer;

    cout << bankruptPlayer->getName()
         << " has declared bankruptcy!\n";

    //Clear the current debt state before transferring assets.
    inDebtState = false;
    playerInDebt = nullptr;
    creditorPlayer = nullptr;
    amountOwed = 0;

    if (creditor != nullptr) {

        // Bankruptcy owed to another player.
        cout << bankruptPlayer->getName()
             << "'s assets are transferred to "
             << creditor->getName() << ".\n";

        bankruptPlayer->transferAssetsTo(*creditor, *this);

    } else {

        // Bankruptcy owed to the Bank.
        cout << bankruptPlayer->getName()
             << "'s properties are returned to the Bank.\n";

        bankruptPlayer->surrenderToBank();

        // Destroy the bankrupt player's Roll Up the Rim cups.
        bankruptPlayer->setRimCups(0);

        //TODO: Update RimCupManager's active cup count.
    }

    checkWinCondition();
}


//--DISPLAY AND GAME STATE--
void GameController::printAssets(bool allPlayers) {
    if (allPlayers) {
        for (const auto& player : players) {
            player->displayAssets(cout);
            cout << endl;
        }
    } else {
        getActivePlayer().displayAssets(cout);
    }
}

bool GameController::checkWinCondition() {
    vector<Player*> activePlayers = getActivePlayersList();

    //Game ends when one or fewer active players remain.
    if (activePlayers.size() <= 1) {

        if (activePlayers.size() == 1) {
            cout << "\nGame Over! "
                 << activePlayers[0]->getName()
                 << " wins!\n";
        }

        return true;
    }

    return false;
}


//--SAVING AND LOADING--
void GameController::saveState(const string& filename) {
    if (!serializer) {
        throw runtime_error("GameSerializer has not been initialized.");
    }

    if (!serializer->save(*this, filename)) {
        cout << "Failed to save game.\n";
        return;
    }

    cout << "Game saved successfully.\n";
}

void GameController::loadState(const string& filename) {
    if (!serializer) {
        throw runtime_error("GameSerializer has not been initialized.");
    }

    if (!board || !rimCupManager) {
        throw runtime_error("Game has not been initialized.");
    }

    if (serializer->load(*this, filename)) {
        cout << "Game loaded successfully.\n";
    } else {
        cout << "Failed to load game.\n";
    }
}


//--PLAYER ACCESS--
Player& GameController::getActivePlayer() {
    if (players.empty() ||
        currentPlayerIndex < 0 ||
        currentPlayerIndex >= static_cast<int>(players.size())) {
        throw runtime_error("No active player available.");
    }

    return *players.at(currentPlayerIndex);
}

bool GameController::hasPlayer(const string& name) {
    for (const auto& player : players) {
        if (player->getName() == name) {
            return true;
        }
    }
    return false;
}

Player& GameController::getPlayerByName(const string& name) {
    for (const auto& player : players) {
        if (player->getName() == name) {
            return *player;
        }
    }
    throw runtime_error("Player not found: " + name);
}

vector<Player*> GameController::getActivePlayersList() {
    vector<Player*> activePlayers;

    for (const auto& player : players) {
        if (!player->isBankrupt()) {
            activePlayers.push_back(player.get());
        }
    }
    return activePlayers;
}


//--COMPONENT ACCESS--
Board& GameController::getBoard() {
    if (!board) {
        throw runtime_error("Board has not been initialized.");
    }

    return *board;
}

RimCupManager& GameController::getRimCupManager() {
    if (!rimCupManager) {
        throw runtime_error("RimCupManager has not been initialized.");
    }

    return *rimCupManager;
}

AuctionManager& GameController::getAuctionManager() {
    if (!auctionManager) {
        throw runtime_error("AuctionManager has not been initialized.");
    }

    return *auctionManager;
}

//starting commandInterpreter's command loop
void GameController::runCommandLoop() {
    if (!commandInterpreter) {
        throw std::runtime_error(
            "Command interpreter has not been initialized."
        );
    }

    commandInterpreter->runCommandLoop();
}


//--TESTING MODE--
void GameController::setTestingMode(bool enabled) {
    testingMode = enabled;
}

bool GameController::isTestingMode() {
    return testingMode;
}


//--TUITION DECISION--
void GameController::setInTuitionDecision(bool inTuition) {
    inTuitionDecision = inTuition;
}
