#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <cctype>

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
#include "TimsLine.h"
#include "CampusBuilding.h"
#include "CollectOSAP.h"

using namespace std;


//--CONSTRUCTOR--
GameController::GameController(bool testingMode)
    : currentPlayerIndex{0},
      hasRolledThisTurn{false},
      testingMode{testingMode},
      inTuitionDecision{false},
      inDebtState{false},
      playerInDebt{nullptr},
      creditorPlayer{nullptr},
      amountOwed{0} {
}


//--DESTRUCTOR--
GameController::~GameController() = default;


//--GAME INITIALIZATION--
void GameController::initNewGame() {
    commandInterpreter = make_unique<CommandInterpreter>(*this);
    rimCupManager = make_unique<RimCupManager>();

    board = make_unique<Board>(*rimCupManager);

    dice = make_unique<Dice>();

    display = make_unique<TextDisplay>(*board, players);
    board->attach(*display);

    //AuctionManager
    auctionManager = make_unique<AuctionManager>();

    serializer = make_unique<GameSerializer>();

    currentPlayerIndex = 0;
    hasRolledThisTurn = false;
    // testingMode = false; This should not be here. We cannot automatically disable testingMode every time.
    inTuitionDecision = false;
    inDebtState = false;
    playerInDebt = nullptr;
    creditorPlayer = nullptr;
    amountOwed = 0;


    //PLAYER SETUP
    players.clear();

    int numPlayers = 0;

    while (numPlayers < 2 || numPlayers > 8) {
        cout << "Enter number of players (2-8): ";

        string input;
        if (!getline(cin, input)) {
            throw runtime_error("Can't read number of players");
        }

        try {
            size_t pos;
            numPlayers = stoi(input, &pos);

            if (pos != input.length() || numPlayers < 2 || numPlayers > 8) {
                cout << "Please enter a number between 2 and 8.\n";
                numPlayers = 0;
            }
        } catch (const exception&) {
            cout << "Invalid input. Please enter a number between 2 and 8.\n";
            numPlayers = 0;
        }
    }

    vector<char> availableTokens = {'R', 'B', 'D', 'P', 'S', '$', 'L', 'H'};

    for (int i = 0; i < numPlayers; ++i) {
        string name;

        //Get a unique player name
        while (true) {
            cout << "Enter name for Player " << (i + 1) << ": ";

            if (!getline(cin, name)) {
                throw runtime_error("Unable to read player name.");
            }

            if (name.empty()) {
                cout << "Name cannot be empty.\n";
                continue;
            }
            
            //BANK is reserved so player cannot choose this name
            if(name == "BANK"){
                cout << "\"BANK\" is a reserved name. Choose another name.\n";
                continue;
            }
            
            // names should be one word so check for more (spaces break the save file and commands)
            bool hasSpace = false;
            for( char c : name){
                if(c == ' ' || c == '\t'){
                    hasSpace = true;
                    break;
                }
            }
            if(hasSpace){
                cout << "Name cannot contain spaces or tabs. Choose another name (single-word only).\n";
                continue;
            }

            bool duplicate = false;

            for (const auto& player : players) {
                if (player->getName() == name) {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate) {
                cout << "That name is already taken. Choose another name.\n";
                continue;
            }

            break;
        }

        //let the player choose an available token
        vector<string> tokenChoices;

        for (char token : availableTokens) {
            tokenChoices.push_back(string(1, token));
        }

        string chosenToken = promptChoice(
            name + ", choose your token:",
            tokenChoices
        );

        if (chosenToken.empty()) {
            throw runtime_error("Unable to read token selection.");
        }

        char token = chosenToken[0];
        if (find(availableTokens.begin(), availableTokens.end(), token)
            == availableTokens.end()) {
            throw runtime_error("Invalid token selection.");
        }

        //Remove chosen token so nobody else uses it
        for (auto it = availableTokens.begin(); it != availableTokens.end(); ++it) {
            if (*it == token) {
                availableTokens.erase(it);
                break;
            }
        }

        players.push_back(make_unique<Player>(name, token));

        cout << name << " joined the game with token " << token << ".\n";
    }

}


//--HELPERS--
//struct for everything a player is offering in a trade
struct TradeOffer{
    vector<string> properties;
    int money = 0;
    bool hasMoney = false;
};

//removes spaces at the beginning and end
string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t");

    if (start == string::npos) {
        return "";
    }

    size_t end = text.find_last_not_of(" \t");
    return text.substr(start, end - start + 1);
}

//checks if string contains a positive integer
bool parseMoneyAmount(const string& text, int& amount) {
    try {
        size_t pos;
        amount = stoi(text, &pos);

        return pos == text.length() && amount > 0;
    }
    catch (...) {
        return false;
    }
}

//converts an offer such as "IC, HH, 200" into its properties and money
bool parseTradeOffer(const string& text, TradeOffer& offer) {
    offer.properties.clear();
    offer.money = 0;
    offer.hasMoney = false;

    size_t start = 0;

    while (start < text.length()) {
        size_t comma = text.find(',', start);

        string item;

        if (comma == string::npos) {
            item = trim(text.substr(start));
            start = text.length();
        } else {
            item = trim(text.substr(start, comma - start));
            start = comma + 1;
        }

        //reject empty items, including consecutive commas
        if (item.empty()) {
            return false;
        }

        int amount = 0;

        if (parseMoneyAmount(item, amount)) {
            //only one money amount is allowed per side
            if (offer.hasMoney) {
                return false;
            }

            offer.money = amount;
            offer.hasMoney = true;
        } else {
            offer.properties.push_back(item);
        }
    }

    //an offer must contain at least one property or money
    return !offer.properties.empty() || offer.hasMoney;
}

//helper for debt trading
bool GameController::attemptDebtTrade(Player& debtor) {
    //Get all active players except debtor
    vector<Player*> activePlayers = getActivePlayersList();

    vector<string> choices;

    for (Player* player : activePlayers) {
        if (player != &debtor && !player->isBankrupt()) {
            choices.push_back(player->getName());
        }
    }

    if (choices.empty()) {
        cout << "There are no players available to trade with.\n";
        return false;
    }

    choices.push_back("cancel");

    //Choose who to trade with
    string targetName = promptChoice( "Who would you like to trade with?",choices);

    if (targetName == "cancel" || targetName.empty()) {
        cout << "Trade cancelled.\n";
        return false;
    }

    Player& target = getPlayerByName(targetName);

    //get both sides of the trade
    string give;
    string receive;

    cout << "What are you offering? (Separate properties with commas, e.g. IA, IC, 100): ";
    if (!getline(cin, give)) {
        return false;
    }

    cout << "What do you want in return? (Separate properties with commas, e.g. HL, 300): ";
    if (!getline(cin, receive)) {
        return false;
    }

    //Display the proposed trade
    cout << debtor.getName() << " offers "
         << give << " to " << target.getName()
         << " in exchange for " << receive << ".\n";

    //Ask the other player to accept or reject
    string response = promptChoice(target.getName() + ", do you accept this trade?", {"accept", "reject"} );

    if (response != "accept") {
        cout << "Trade rejected or cancelled.\n";
        return false;
    }

    //Execute the trade
    if (!tryTrade(debtor, target, give, receive)) {
        cout << "Trade could not be completed. Check the offered assets.\n";
        return false;
    }

    cout << "Trade completed successfully.\n";
    return true;
}

//helper for debt
void GameController::resolveDebt(Player& debtor) {
    while (debtor.getMoney() < amountOwed && !debtor.isBankrupt()) {

        cout << debtor.getName() << " owes $"<< amountOwed << ".\n";

        cout << "Current money: $" << debtor.getMoney() << "\n";

        string choice = promptChoice("How would you like to resolve your debt?", {"mortgage", "sell improvements", "trade", "bankrupt"} );

        if (choice.empty()) {
            throw runtime_error("Input ended during debt resolution.");
        }

        if (choice == "mortgage") {
            vector<string> choices;

            for (OwnableProperty* property : debtor.getOwnedProperties()) {
                if (!property->isMortgaged() &&
                    property->getImprovementCount() == 0) {
                    choices.push_back(property->getName());
                }
            }

            if (choices.empty()) {
                cout << "You have no properties available to mortgage.\n";
                continue;
            }

            choices.push_back("cancel");

            string selected = promptChoice("Which property would you like to mortgage?",choices);

            if (selected == "cancel") continue;

            OwnableProperty& property = board->getProperty(selected);

            if (property.mortgage()) {
                cout << selected << " has been mortgaged.\n";
            } else {
                cout << "Could not mortgage " << selected << ".\n";
            }
        }
        else if (choice == "sell improvements") {
            vector<string> choices;

            for (OwnableProperty* property : debtor.getOwnedProperties()) {
                CampusBuilding* building = dynamic_cast<CampusBuilding*>(property);

                if (building != nullptr &&
                    building->getImprovementCount() > 0) {
                    choices.push_back(building->getName());
                }
            }

            if (choices.empty()) {
                cout << "You have no improvements to sell.\n";
                continue;
            }

            choices.push_back("cancel");

            string selected = promptChoice("Which building would you like to sell an improvement from?",choices);

            if (selected == "cancel") continue;

            CampusBuilding* building = dynamic_cast<CampusBuilding*>(&board->getProperty(selected));

            if (building != nullptr && building->sellImprovements(*board)) {
                cout << "Sold one improvement from " << selected << ".\n";
            } else {
                cout << "Could not sell an improvement from " << selected << ".\n";
            }
        }
        else if (choice == "trade") {
            attemptDebtTrade(debtor);
        }
        else if (choice == "bankrupt") {
            declareBankruptcy();
            return;
        }
    }
}


//--TURN MANAGEMENT--
void GameController::executeRoll(int d1, int d2, bool isTestingRoll) {

    //check if game components exist
    if (!board || !dice) {
        throw runtime_error("Board has not been initialized.");
    }

    //check if player is allowed to roll
    if (inDebtState || inTuitionDecision) {
        throw runtime_error("Cannot roll while resolving another action.");
    }

    if (hasRolledThisTurn) {
        throw runtime_error("You have already rolled this turn.");
    }

    Player& player = getActivePlayer();

    if (player.isBankrupt()) {
        throw runtime_error("Bankrupt players cannot roll.");
    }

    //Check testing mode
    if (isTestingRoll && !testingMode) {
        throw runtime_error("Testing mode not enabled.");
    }

    if(players[currentPlayerIndex]->isInTimsLine()){ // if current player in tims line, run TimsLine event
        if(dynamic_cast<TimsLine&>(getBoard().getSquare(10)).turnInLine(*players[currentPlayerIndex], *dice, *rimCupManager, *this)){
            hasRolledThisTurn = false;
        }else{
            // Player cannot roll again
            hasRolledThisTurn = true;
            return;
        }
    }

    //Roll the dice
    int total;

    if (isTestingRoll) {
        total = dice->rollTesting(d1, d2);
    } else {
        total = dice->roll();
    }

    bool doubles = dice->isDoubles();

    cout << player.getName() << " rolled " << dice->getDie1() << " and " << dice->getDie2() << ".\n";

    cout << "Total: " << total << "\n";

    //--THREE CONSECUTIVE DOUBLES--
    if (doubles && dice->getDoublesStreak() == 3) {

        player.setInTimsLine(true);
        player.setTurnsInTimsLine(0);

        board->sendPlayerTo(player, 10, false);

        //print the updated board first
        display->printBoard(cout);

        //rrint the messages afterward
        cout << player.getName() << " rolled three consecutive doubles and goes to Tims Line!\n";

        dice->resetStreak();
        hasRolledThisTurn = true;

        return;
    }

    //--NORMAL MOVEMENT--
    int oldPosition = player.getPosition();

    //Move the player without printing the OSAP message yet
    //board now prints out first
    board->movePlayer(player, total, false);

    //always show updated board before any other roll/landing messages
    display->printBoard(cout);

    cout << player.getName() << " rolled "
         << dice->getDie1() << " and " << dice->getDie2() << ".\n";

    cout << "Total: " << total << "\n";

    //OSAP msg
    if (oldPosition + total >= 40) {
        int osapPay = dynamic_cast<CollectOSAP&>(board->getSquare(0)).getPayout();

        cout << player.getName()
             << (player.getPosition() == 0 ? " landed on" : " passed")
             << " Collect OSAP and received $" << osapPay << ".\n";
    }

    printMessage(player.getName() + " moved to position " + to_string(player.getPosition()) + ".\n");

    board->getSquare(player.getPosition()).landOn(player, *this);

    //--CHECK WHETHER PLAYER CAN ROLL AGAIN--
    if (player.isBankrupt() || player.isInTimsLine() || inDebtState || inTuitionDecision) {
        hasRolledThisTurn = true;
    }
    else if (doubles) {
        cout << "Doubles! " << player.getName() << " gets another roll.\n";
        hasRolledThisTurn = false;
    }
    else {
        hasRolledThisTurn = true;
    }
}

//move to next player that isn't bankrupt
void GameController::nextTurn() {
    //checking if player exists
    if (players.empty()) {
        throw runtime_error("No players available.");
    }

    if (inDebtState || inTuitionDecision) {
        cout << "You must resolve your current decision first.\n";
        return;
    }

    if (!hasRolledThisTurn) {
        cout << "You must roll before ending your turn!\n";
        return;
    }
    //player counter (don't want infinite loop if everyone is bankrupt)
    int checked = 0;
    //move player
    do {
        //0 = p1, 1 = p2, 2 = p3, 3 = p4
        currentPlayerIndex = (currentPlayerIndex + 1) % players.size();
        ++checked;
    }
    //skipping bankrupt players
    while (players[currentPlayerIndex]->isBankrupt() && checked < static_cast<int>(players.size()));
    //Reset turn for next player
    hasRolledThisTurn = false;
    dice->resetStreak(); // doubles count starts fresh for the next player

    printMessage("It is now " + players[currentPlayerIndex]->getName() + "'s turn.");

    //checking if we've checked all players without finding active one
    if (checked == static_cast<int>(players.size()) &&
        players[currentPlayerIndex]->isBankrupt()) {
        checkWinCondition();
        return;
    }
}

string GameController::promptChoice(const string& prompt, const vector<string>& choices) {
    if (!commandInterpreter) {
        throw runtime_error("CommandInterpreter has not been initialized.");
    }

    return commandInterpreter->promptChoice(prompt, choices);
}


//--PROPERTY MANAGEMENT--
bool GameController::improveProperty(const string& propertyName,bool isBuy) {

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

    if (block == MonopolyBlock::ResidenceBlock || block == MonopolyBlock::AthleticBlock) {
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

bool GameController::mortgageProperty(const string& propertyName,bool isMortgage) {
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
    if (!validateTradeTerms(from, to, giveStr, receiveStr)) {
        cout << "Trade rejected: invalid trade terms.\n";
        return false;
    }

    TradeOffer give;
    TradeOffer receive;

    parseTradeOffer(giveStr, give);
    parseTradeOffer(receiveStr, receive);

    //find all properties being exchanged
    vector<OwnableProperty*> propertiesFrom;
    vector<OwnableProperty*> propertiesTo;

    for (const string& name : give.properties) {
        propertiesFrom.push_back(&board->getProperty(name));
    }

    for (const string& name : receive.properties) {
        propertiesTo.push_back(&board->getProperty(name));
    }

    //calculate mandatory mortgage fees
    int feeOwedByFrom = 0;
    int feeOwedByTo = 0;

    for (OwnableProperty* property : propertiesTo) {
        if (property->isMortgaged()) {
            feeOwedByFrom += property->getPurchaseCost() / 10;
        }
    }

    for (OwnableProperty* property : propertiesFrom) {
        if (property->isMortgaged()) {
            feeOwedByTo += property->getPurchaseCost() / 10;
        }
    }

    //Calculate each player's total mandatory payment
    long long totalFromMustPay = feeOwedByFrom + give.money;
    long long totalToMustPay = feeOwedByTo + receive.money;

    if (totalFromMustPay > from.getMoney() ||
        totalToMustPay > to.getMoney()) {
        cout << "Trade rejected: a player cannot afford the cash "
             << "and mandatory mortgage transfer fees.\n";
        return false;
    }

    //Ask each recipient whether they want to immediately unmortgage
    //any mortgaged properties they are receiving
    vector<bool> unmortgageForTo(propertiesFrom.size(), false);
    vector<bool> unmortgageForFrom(propertiesTo.size(), false);

    long long optionalCostForTo = 0;
    long long optionalCostForFrom = 0;

    //ask "to" about properties offered by "from"
    for (size_t i = 0; i < propertiesFrom.size(); ++i) {
        OwnableProperty* property = propertiesFrom[i];

        if (!property->isMortgaged()) {
            continue;
        }

        string choice = promptChoice(
            to.getName() + ", do you want to immediately unmortgage " +
            property->getName() + " for 50% of its original purchase price?",
            {"yes", "no"}
        );

        if (choice.empty()) {
            cout << "Trade cancelled.\n";
            return false;
        }

        if (choice == "yes") {
            unmortgageForTo[i] = true;
            optionalCostForTo += property->getPurchaseCost() / 2;
        }
    }

    //ask "from" about properties offered by "to"
    for (size_t i = 0; i < propertiesTo.size(); ++i) {
        OwnableProperty* property = propertiesTo[i];

        if (!property->isMortgaged()) {
            continue;
        }

        string choice = promptChoice(
            from.getName() + ", do you want to immediately unmortgage " +
            property->getName() + " for 50% of its original purchase price?",
            {"yes", "no"}
        );

        if (choice.empty()) {
            cout << "Trade cancelled.\n";
            return false;
        }

        if (choice == "yes") {
            unmortgageForFrom[i] = true;
            optionalCostForFrom += property->getPurchaseCost() / 2;
        }
    }

    //If a player cannot afford all their optional unmortgage payments,
    //one of their optional unmortgages will happen.
    if (totalToMustPay + optionalCostForTo > to.getMoney()) {
        cout << to.getName()
             << " cannot afford all their immediate unmortgage payments. "
             << "Those properties will remain mortgaged.\n";

        fill(unmortgageForTo.begin(), unmortgageForTo.end(), false);
    }

    if (totalFromMustPay + optionalCostForFrom > from.getMoney()) {
        cout << from.getName()
             << " cannot afford all their immediate unmortgage payments. "
             << "Those properties will remain mortgaged.\n";

        fill(unmortgageForFrom.begin(), unmortgageForFrom.end(), false);
    }

    // Transfer the cash being exchanged.
    if (give.hasMoney && !from.pay(give.money, to)) {
        cout << "Trade rejected: " << from.getName()
             << " could not make the payment.\n";
        return false;
    }

    if (receive.hasMoney && !to.pay(receive.money, from)) {
        cout << "Trade rejected: " << to.getName()
             << " could not make the payment.\n";
        return false;
    }

    // Collect mandatory mortgage transfer fees.
    if (feeOwedByFrom > 0) {
        if (!from.payBank(feeOwedByFrom)) {
            cout << "Could not collect mortgage fees from "
                 << from.getName() << ".\n";
            return false;
        }

        cout << from.getName() << " paid $" << feeOwedByFrom
             << " in mortgage transfer fees.\n";
    }

    if (feeOwedByTo > 0) {
        if (!to.payBank(feeOwedByTo)) {
            cout << "Could not collect mortgage fees from "
                 << to.getName() << ".\n";
            return false;
        }

        cout << to.getName() << " paid $" << feeOwedByTo
             << " in mortgage transfer fees.\n";
    }

    // Collect optional immediate unmortgage payments.
    for (size_t i = 0; i < propertiesFrom.size(); ++i) {
        if (unmortgageForTo[i]) {
            OwnableProperty* property = propertiesFrom[i];
            int cost = property->getPurchaseCost() / 2;

            if (to.payBank(cost)) {
                property->setMortgaged(false);

                cout << to.getName() << " paid $" << cost
                     << " to immediately unmortgage "
                     << property->getName() << ".\n";
            }
        }
    }

    for (size_t i = 0; i < propertiesTo.size(); ++i) {
        if (unmortgageForFrom[i]) {
            OwnableProperty* property = propertiesTo[i];
            int cost = property->getPurchaseCost() / 2;

            if (from.payBank(cost)) {
                property->setMortgaged(false);

                cout << from.getName() << " paid $" << cost
                     << " to immediately unmortgage "
                     << property->getName() << ".\n";
            }
        }
    }

    // Transfer all properties offered by "from".
    for (OwnableProperty* property : propertiesFrom) {
        from.removeProperty(*property);
        property->setOwner(to);
        to.addProperty(*property);

        cout << property->getName() << " transferred from "
             << from.getName() << " to " << to.getName() << ".\n";
    }

    // Transfer all properties offered by "to".
    for (OwnableProperty* property : propertiesTo) {
        to.removeProperty(*property);
        property->setOwner(from);
        from.addProperty(*property);

        cout << property->getName() << " transferred from "
             << to.getName() << " to " << from.getName() << ".\n";
    }

    cout << "Trade completed between " << from.getName()
         << " and " << to.getName() << ".\n";

    return true;
}

bool GameController::validateTradeTerms(
    Player& from,
    Player& to,
    const string& giveStr,
    const string& receiveStr
) {
    if (!board || &from == &to || from.isBankrupt() || to.isBankrupt()) {
        return false;
    }

    TradeOffer give;
    TradeOffer receive;

    if (!parseTradeOffer(giveStr, give) ||
        !parseTradeOffer(receiveStr, receive)) {
        return false;
    }

    //trade must involve at least one property
    if (give.properties.empty() && receive.properties.empty()) {
        return false;
    }

    //check if each player can afford their cash offer
    if (give.hasMoney && !from.canAfford(give.money)) {
        return false;
    }

    if (receive.hasMoney && !to.canAfford(receive.money)) {
        return false;
    }

    //Validate every property offered by "from"
    for (size_t i = 0; i < give.properties.size(); ++i) {
        const string& propertyName = give.properties[i];

        if (!board->hasProperty(propertyName)) {
            return false;
        }

        OwnableProperty& property = board->getProperty(propertyName);

        if (property.getOwner() != &from) {
            return false;
        }

        if (board->hasMonopolyImprovements(property.getBlock())) {
            return false;
        }

        //Prevent offering the same property twice
        if (find(give.properties.begin(),
                 give.properties.begin() + i,
                 propertyName) != give.properties.begin() + i) {
            return false;
        }
    }

    //Validate every property offered by "to"
    for (size_t i = 0; i < receive.properties.size(); ++i) {
        const string& propertyName = receive.properties[i];

        if (!board->hasProperty(propertyName)) {
            return false;
        }

        OwnableProperty& property = board->getProperty(propertyName);

        if (property.getOwner() != &to) {
            return false;
        }

        if (board->hasMonopolyImprovements(property.getBlock())) {
            return false;
        }

        //Prevent offering the same property twice
        if (find(receive.properties.begin(),
                 receive.properties.begin() + i,
                 propertyName) != receive.properties.begin() + i) {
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
    if (inDebtState) {
        throw runtime_error("A debt-resolution loop is already active.");
    }

    inDebtState = true;
    playerInDebt = &debtor;
    creditorPlayer = &creditor;
    amountOwed = debt;

    try {
        resolveDebt(debtor);
        if (!debtor.isBankrupt() && debtor.getMoney() >= amountOwed) {
            if (debtor.pay(amountOwed, creditor)) {
                cout << debtor.getName() << " paid $" << amountOwed
                     << " to " << creditor.getName() << ".\n";
            }
        }
    } catch (...) {
        inDebtState = false;
        playerInDebt = nullptr;
        creditorPlayer = nullptr;
        amountOwed = 0;
        throw;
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
    if (inDebtState) {
        throw runtime_error("A debt-resolution loop is already active.");
    }

    inDebtState = true;
    playerInDebt = &debtor;
    creditorPlayer = nullptr;
    amountOwed = debt;

    try {
        resolveDebt(debtor);
        if (!debtor.isBankrupt() && debtor.getMoney() >= amountOwed) {
            if (debtor.payBank(amountOwed)) {
                cout << debtor.getName() << " paid $" << amountOwed
                     << " to the Bank.\n";
            }
        }
    } catch (...) {
        inDebtState = false;
        playerInDebt = nullptr;
        creditorPlayer = nullptr;
        amountOwed = 0;
        throw;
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

    cout << bankruptPlayer->getName() << " has declared bankruptcy!\n";

    //clear current debt state before transferring assets
    inDebtState = false;
    playerInDebt = nullptr;
    creditorPlayer = nullptr;
    amountOwed = 0;

    if (creditor != nullptr) {

        //Bankruptcy owed to another player
        cout << bankruptPlayer->getName() << "'s assets are transferred to " << creditor->getName() << ".\n";

        //Transfer money, properties, and cups
        bankruptPlayer->transferAssetsTo(*creditor, *this);

        //Synchronize the cup manager's internal counts
        rimCupManager->setPlayerCups(*bankruptPlayer, 0);
        rimCupManager->setPlayerCups(*creditor, creditor->getRimCups() );

    } else {

        //Bankruptcy owed to the Bank
        cout << bankruptPlayer->getName() << "'s properties are returned to the Bank.\n";

        bankruptPlayer->surrenderToBank();

        //Destroy the bankrupt player's Roll Up the Rim cups
        bankruptPlayer->setRimCups(0);

        rimCupManager->destroyPlayerCups(*bankruptPlayer);
    }

    checkWinCondition();
}

void GameController::printBoard(){
    display->printBoard(cout);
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

void GameController::printMessage(const string& msg){
    display->printMessage(cout, msg);
}

bool GameController::checkWinCondition() const{
    vector<Player*> activePlayers = getActivePlayersList();

    //Game ends when one or fewer active players remain.
    if (activePlayers.size() <= 1) {

        if (activePlayers.size() == 1) {
            cout << "\nGame Over! " << activePlayers[0]->getName() << " wins!\n";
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

bool GameController::loadState(const string& filename) {
    // Check to initialize defaults.
    if(!commandInterpreter) commandInterpreter = make_unique<CommandInterpreter>(*this);
    if(!serializer) serializer = make_unique<GameSerializer>();
    if (!rimCupManager) rimCupManager = make_unique<RimCupManager>();
    if(!board) board = make_unique<Board>(*rimCupManager);
    if(!dice) dice = make_unique<Dice>();
    if(!display){
        display = make_unique<TextDisplay>(*board, players);
        board->attach(*display);
    }
    if(!auctionManager) auctionManager = make_unique<AuctionManager>();

    currentPlayerIndex = 0;
    hasRolledThisTurn = false;
    inTuitionDecision = false;
    inDebtState = false;
    playerInDebt = nullptr;
    creditorPlayer = nullptr;
    amountOwed = 0;

    if (serializer->load(*this, filename)) {
        cout << "Game loaded successfully.\n";
    } else {
        cout << "Failed to load game.\n";
        return false;
    }
    return true;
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

vector<Player*> GameController::getActivePlayersList() const {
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

Board& GameController::getBoard() const { // Getter but constant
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

const Dice& GameController::getDice() const{
    if(!dice){
        throw runtime_error("Dice has not been intialized.");
    }

    return *dice;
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