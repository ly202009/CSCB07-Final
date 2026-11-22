#include <iostream>
#include <stdexcept>
#include "gamecontroller.h"
#include "player.h"
#include "board.h"
#include "textdisplay.h"
#include "dice.h"
#include "rimcupmanager.h"
#include "auctionmanager.h"
#include "gameserializer.h"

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
    // TODO:
    // 1. Create RimCupManager.
    // 2. Create Board using RimCupManager.
    // 3. Create and initialize players.
    // 4. Create Dice.
    // 5. Create AuctionManager.
    // 6. Create GameSerializer.
    // 7. Create TextDisplay using Board and players.
    // 8. Attach TextDisplay to Board as an observer.
}


//--TURN MANAGEMENT--
void GameController::executeRoll(int d1, int d2, bool isTestingRoll) {
    //TODO:
    // 1. Check whether the player is allowed to roll.
    // 2. Roll normally or use the testing dice values.
    // 3. Check for doubles.
    // 4. Move the active player.
    // 5. Handle the square the player lands on.
}

void GameController::nextTurn() {
    //TODO:
    // 1. Move to the next non-bankrupt player.
    // 2. Reset hasRolledThisTurn.
    // 3. Reset any turn-specific state.
}


//--PROPERTY MANAGEMENT--
bool GameController::improveProperty(
    const string& propertyName,
    bool isBuy
) {
    //TODO: Validate and buy or sell an improvement.
    return false;
}

bool GameController::mortgageProperty(
    const string& propertyName,
    bool isMortgage
) {
    //TODO: Validate and mortgage or unmortgage property.
    return false;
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

