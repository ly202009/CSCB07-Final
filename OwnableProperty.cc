#include "OwnableProperty.h"
#include "Player.h"
#include "GameController.h"
#include "Board.h"
#include "Dice.h"
#include "AuctionManager.h"
#include <string>
#include <vector>

OwnableProperty::OwnableProperty(const std::string &name, int index, int purchaseCost, MonopolyBlock block)
    : Square{name, index}, purchaseCost{purchaseCost}, mortgaged{false}, block{block}, owner{nullptr} {}

// -- LANDING --
void OwnableProperty::landOn(Player &p, GameController &game) {
    // if nobody owns it, ask the player to buy it. If they say no (or can't pay), auction it
    if (owner == nullptr) {
        std::vector<std::string> choices{"yes", "no"};

        std::string answer = game.promptChoice("Would you like to buy " + name + "? (Cost: $" + std::to_string(purchaseCost) + ")\nCurrent Balance: $" + std::to_string(p.getMoney()) + " (yes/no)", choices);

        if (answer == "yes" && p.payBank(purchaseCost)) {
            owner = &p;
            p.addProperty(*this);
            return;
        }
        game.getAuctionManager().startAuction(*this, game.getActivePlayersList(), game);
        return;
    }

    // Own property, or mortgaged: then no tuition.
    if (owner == &p || mortgaged) return;

    const Dice &dice = game.getDice();
    int tuition = calculateTuition(dice.getDie1() + dice.getDie2(), game.getBoard());
    if (!p.pay(tuition, *owner)) {
        game.enterDebtLoop(p, *owner, tuition);
    }
    if(!p.isBankrupt()){
        game.printMessage(p.getName() + " paid $" + std::to_string(tuition) + " to " + owner->getName() + ".");
    }
}

// MORTAGes

bool OwnableProperty::mortgage() {
    if(owner == nullptr || mortgaged){
        return false;
    }
    if(getImprovementCount() > 0){
        return false; // improvements should be sold first
    }
    mortgaged = true;
    owner->receive(purchaseCost / 2);
    return true;
}

bool OwnableProperty::unmortgage(bool paidImmediateFee){
    if(owner == nullptr || !mortgaged){
        return false;
    }
    int cost = purchaseCost / 2;
    if (!paidImmediateFee){
        cost = cost + purchaseCost / 10;
    }
    if (!owner->payBank(cost)){
        return false;
    }
    mortgaged = false;
    return true;
}

// -- Ownership --
void OwnableProperty::transferOwnership(Player &newOwner, GameController &game){
    if(owner != nullptr){
        owner->removeProperty(*this);
    }
    owner = &newOwner;
    newOwner.addProperty(*this);
    
    if(mortgaged){
        int fee = purchaseCost / 10;
        if(!newOwner.payBank(fee)){
            game.enterBankDebtLoop(newOwner, fee);
        }
    }

}

// -- GETTERS -- 

int OwnableProperty::getPurchaseCost() const {
    return purchaseCost;
}

bool OwnableProperty::isMortgaged() const {
    return mortgaged;
}

MonopolyBlock OwnableProperty::getBlock() const {
    return block;
}

Player *OwnableProperty::getOwner() const {
    return owner;
}

int OwnableProperty::getImprovementCount() const {
    return 0;
}

int OwnableProperty::getNetWorthContribution() const {
    return purchaseCost;
}

// -- Setters --

void OwnableProperty::setMortgaged(bool state) {
    mortgaged = state;
}

void OwnableProperty::setOwner(Player &newOwner) {
    owner = &newOwner;
}

void OwnableProperty::resetOwner() {
    owner = nullptr;
}
