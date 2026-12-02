#include "AuctionManager.h"
#include "OwnableProperty.h"
#include "Player.h"
#include "GameController.h"
#include "Board.h"
#include <iostream>

//ctor
AuctionManager::AuctionManager() : currentHighBid{0}, currentWinner{nullptr} {}

void AuctionManager::startAuction(OwnableProperty &property, const std::vector<Player *> &activePlayers, GameController &game){
    currentHighBid = 0;
    currentWinner = nullptr;

    // everyone who hasn't withdrawn yet
    std::vector<Player*> bidders = activePlayers;
    
    // positon in bidders of whoever's turn it is currently
    int i = 0;
    
    while(!bidders.empty()){
        //if only the highest bidder is left, then they win
        if(bidders.size() == 1 && bidders.at(0) == currentWinner){
            break;
        }
        
        //if one pass through is done but auction is still going, 
        // reset the index so it can go for more than 1 round
        int numBidders = bidders.size();
        if(i >= numBidders){
            i = 0;
        }
        Player *bidder = bidders.at(i);

        if(bidder == currentWinner){
            //skip the winner cuz he's already winning
            i++;
            continue;
        }

        int bid = promptBidder(*bidder, currentHighBid,  property.getName(), game);

        if(bid == -1){
            // withdraw and remove this bidder from the auction
            // don't move i since the next player slides into this spot
            bidders.erase(bidders.begin() + i);
        }
        else{
            currentHighBid = bid;
            currentWinner = bidder;
            i++;
        }

    }

    // nobody bid: then the property stay with the bank
    if(currentWinner == nullptr){
        return;
    }

    currentWinner->payBank(currentHighBid);
    property.setOwner(*currentWinner);
    currentWinner->addProperty(property);

    game.getBoard().notifyObservers();

    std::cout << currentWinner->getName()
         << " won the auction for "
         << property.getName()
         << " with a bid of $"
         << currentHighBid << ".\n";

    game.printBoard();
}

int AuctionManager::promptBidder(Player &bidder, int minBid, const std::string &propertyName, GameController &game){
    // only offer rases the bidder can afford
    std::vector<int> raises{1, 10, 50, 100};
    std::vector<std::string> choices;
    for(int raise : raises){
        if(bidder.canAfford(minBid + raise)){
            choices.push_back("raise " + numberToText(raise));
        }
    }
    choices.push_back("withdraw");
    
    std::string prompt = bidder.getName() + ", the current bid on " + propertyName 
                        + " is $" + numberToText(minBid) + ". Raise or withdraw?";
    
    std::string answer = game.promptChoice(prompt, choices);

    for(int raise : raises){
        if(answer == "raise " + numberToText(raise)){
            return minBid + raise;
        }
    }

    return -1; // "withdraw" or input ended
}

std::string AuctionManager::numberToText(int n) const{
    if(n == 0){
        return "0";
    }

    std::string result;
    while(n > 0){
        //extract the last digit (rightmost one)
        char digit = '0' + n % 10;
        // prepend it to the front
        result = digit + result;
        //remove the last digit (rightmost one) from the actual number
        n = n / 10;
    }

    return result;
}