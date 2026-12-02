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

    // Property is unowned -> offer it for purchase
    if (owner == nullptr) {
        std::vector<std::string> choices{"yes", "no"};

        std::string answer = game.promptChoice(
            "Would you like to buy " + name +
            "? (Cost: $" + std::to_string(purchaseCost) +
            ")\nCurrent Balance: $" + std::to_string(p.getMoney()) +
            " (yes/no)",
            choices
        );

        if (answer == "yes" && p.payBank(purchaseCost)) {
            owner = &p;
            p.addProperty(*this);

            std::cout << p.getName() << " purchased " << name
                 << " for $" << purchaseCost << ".\n";

            return;
        }

        game.getAuctionManager().startAuction(
            *this, game.getActivePlayersList(), game
        );
        return;
    }

    // No tuition if the player owns the property or it is mortgaged
    if (owner == &p || mortgaged) {
        return;
    }

    // Calculate tuition
    const Dice &dice = game.getDice();

    int tuition = calculateTuition(
        dice.getDie1() + dice.getDie2(),
        game.getBoard()
    );

    std::cout << p.getName() << " landed on " << name
         << ", owned by " << owner->getName()
         << ". Tuition: $" << tuition << ".\n";

    // Transfer tuition to the property owner
    if (p.pay(tuition, *owner)) {
        std::cout << p.getName() << " paid $" << tuition
             << " to " << owner->getName() << ".\n";
    } else {
        std::cout << p.getName() << " cannot afford the $"
             << tuition << " tuition.\n";

        game.enterDebtLoop(p, *owner, tuition);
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
