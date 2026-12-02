#include "Player.h"
#include "OwnableProperty.h"
#include "GameController.h"
#include "MonopolyBlock.h"


//ctor
Player::Player(const std::string &name, char token, int money, int position, bool bankrupt)
    : name{name}, token{token}, money{money}, position{position}, bankrupt{bankrupt} {}

// -- MONEY -- 
bool Player::canAfford(int amount) const {
    if(this->money >= amount){
        return true;
    }
    else{
        return false;
    }
}

bool Player::pay(int amount, Player &playerPaidTo){
    if(amount < 0 || !canAfford(amount)){
        return false;
    }
    money = money - amount;
    playerPaidTo.receive(amount);
    return true;
}

bool Player::payBank(int amount){
    if(amount < 0 || !canAfford(amount)){
        return false;
    }
    money = money - amount;
    return true;
}

void Player::receive(int amount){
    money += amount;
}

int Player::calculateTotalWorth() const{
    int total = money;
    for(OwnableProperty *prop : ownedProperties){
        // for each property report its printed price + cost of its improvements (if any)
        total += prop->getNetWorthContribution();
    }
    return total;
}

// -- PROPERTIES --
void Player::addProperty(OwnableProperty &property) {
    // check for duplicates
    for (OwnableProperty *prop : ownedProperties) {
        if (prop == &property) return;
    }
    ownedProperties.push_back(&property);
}

void Player::removeProperty(OwnableProperty &property) {
    for (auto it = ownedProperties.begin(); it != ownedProperties.end(); ++it) {
        if (*it == &property) {
            ownedProperties.erase(it);
            return;
        }
    }
}

// -- BANKRUPTY SECITON---
void Player::transferAssetsTo(Player &playerTransferredTo, GameController &game){
    // step 1 moeny
    playerTransferredTo.receive(money);
    this->money = 0;

    //setp 2 rim cups 
    playerTransferredTo.setRimCups(playerTransferredTo.getRimCups() + rimCups);
    rimCups = 0;

    //step 3 properties (receiving a mortgaged proprety merans payying the bank 10% of its price)
    int mortgageFees = 0;
    for(OwnableProperty *prop : ownedProperties){
        prop->setOwner(playerTransferredTo);
        playerTransferredTo.addProperty(*prop);
        if(prop->isMortgaged()){
            mortgageFees += prop->getPurchaseCost() / 10;
        }
    }
    ownedProperties.clear();
    bankrupt = true;
    
    //step 4 charge fees and go into debpt with bank if cant 
    if(mortgageFees > 0 && !playerTransferredTo.payBank(mortgageFees)){
        game.enterBankDebtLoop(playerTransferredTo, mortgageFees);
    }
}

std::vector<OwnableProperty*> Player::surrenderToBank(){
    std::vector<OwnableProperty*> returned = ownedProperties;
    for(OwnableProperty *prop : returned){
        prop->resetOwner(); // property goes back to bank
        prop->setMortgaged(false); // returned as unmortgaged properties
    }
    ownedProperties.clear();
    money = 0;
    bankrupt = true;
    //rim cups r destroyed by GameController calling RimCupManager::destroyPlayerCups(*this)
    // since the manager also has to lower its coutb of  active cups
    return returned;
}

// -- OUTPUT SEction --
void Player::displayAssets(std::ostream &out) const {
    out << name << " (" << token << ")\n";
    out << " Money: $" << money << "\n";
    out << " Roll Up the Rim cups: " << rimCups << "\n";
    out << " Properties:";
    if(ownedProperties.empty()){
        out << " none\n";
    }
    else{
        out << "\n";
        for(OwnableProperty *prop : ownedProperties){
            out << "    [";
            switch(prop->getBlock()){
                case MonopolyBlock::Heritage:
                    out << "Heritage";
                    break;
                case MonopolyBlock::Culture:
                    out << "Culture";
                    break;
                case MonopolyBlock::Outdoors:
                    out << "Outdoors";
                    break;
                case MonopolyBlock::Core:
                    out << "Core";
                    break;
                case MonopolyBlock::Learning:
                    out << "Learning";
                    break;
                case MonopolyBlock::North:
                    out << "North";
                    break;
                case MonopolyBlock::Community:
                    out << "Community";
                    break;
                case MonopolyBlock::Flagship:
                    out << "Flagship";
                    break;
                case MonopolyBlock::ResidenceBlock:
                    out << "Residence";
                    break;
                case MonopolyBlock::AthleticBlock:
                    out << "Athletic Facility";
                    break;
                default:
                    out << "No Block";
                    break;
            }
            out << "] " << prop->getName();
            if(prop->isMortgaged()){
                out << " (mortgaged)";
            }
            else if (prop->getImprovementCount() > 0){
                out << " (" << prop->getImprovementCount() << " improvements)";
            }
            out << "\n";
        }
    }
    out << " Total worth: $" << calculateTotalWorth() << "\n";
}

// --- GETTERS ---
const std::string &Player::getName() const { 
    return name; 
}

char Player::getToken() const { 
    return token; 
}

int Player::getMoney() const { 
    return money; 
}

int Player::getPosition() const { 
    return position; 
}

bool Player::isInTimsLine() const { 
    return inTimsLine; 
}

int Player::getTurnsInTimsLine() const { 
    return turnsInTimsLine; 
}

int Player::getRimCups() const { 
    return rimCups; 
}

bool Player::isBankrupt() const { 
    return bankrupt; 
}

const std::vector<OwnableProperty*> &Player::getOwnedProperties() const { 
    return ownedProperties; 
}

// -- SETTERS --- 
void Player::setMoney(int amount) { 
    money = amount; 
}

void Player::setPosition(int pos) { 
    position = pos; 
}

void Player::setInTimsLine(bool inLine) { 
    inTimsLine = inLine; 
}

void Player::setTurnsInTimsLine(int turns) { 
    turnsInTimsLine = turns; 
}

void Player::setRimCups(int cups) { 
    rimCups = cups; 
}
