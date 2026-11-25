#include <iostream>
#include <stdexcept>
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
    interpreter = make_unique<CommandInterpreter>(*this);
    rimCupManager = make_unique<RimCupManager>();

    board = make_unique<Board>();

    dice = make_unique<Dice>();

    //dummies
    players.push_back(make_unique<Player>("Alice", 'G'));
    players.push_back(make_unique<Player>("Bob", 'B'));

    display = make_unique<TextDisplay>(*board, players);
    board->attach(*display);

    //AuctionManager
    //GameSerializer
    currentPlayerIndex = 0;
    hasRolledThisTurn = false;
    testingMode = false;
    inTuitionDecision = false;
    inDebtState = false;
    playerInDebt = nullptr;
    creditorPlayer = nullptr;
    amountOwed = 0;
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
    return interpreter->promptChoice(prompt, choices);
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

    if (property.getOwner() != &player) {
        return false;
    }

    if (block == MonopolyBlock::ResidenceBlock ||
        block == MonopolyBlock::AthleticBlock) {
        return false;
    }
    if (!board->isMonopolyOwned(block, player)) {
        return false;
    }

    //TODO: Convert property to CampusBuilding.
    //TODO: Buy or sell improvements.
    //waiting for CampusBuilding
    return false;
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
        retunr false;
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
    //TODO:
    // 1. Validate the trade terms.
    // 2. Check ownership and available funds.
    // 3. Transfer money, properties, or other assets.
    return false;
}

bool GameController::validateTradeTerms(
    Player& from,
    Player& to,
    const string& giveStr,
    const string& receiveStr
) {
    //TODO: Check whether both sides of the trade are valid.
    return false;
}


//--DEBT AND BANKRUPTCY--
void GameController::enterDebtLoop(
    Player& playerInDebt,
    Player& playerOwedTo,
    int amountOwed
) {
    //TODO: Handle debt owed to another player.
}

void GameController::enterBankDebtLoop(
    Player& playerInDebt,
    int amountOwed
) {
    //TODO: Handle debt owed to the bank.
}

void GameController::declareBankruptcy() {
    //TODO: Handle bankruptcy and transfer or surrender assets.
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
    // TODO: Check whether only one active player remains.
    return false;
}


//--SAVING AND LOADING--
void GameController::saveState(const string& filename) {
    //TODO: Call GameSerializer to save the game.
}

void GameController::loadState(const string& filename) {
    //TODO: Call GameSerializer to load the game.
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
