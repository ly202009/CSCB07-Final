#ifndef AUCTIONMANAGER_H
#define AUCTIONMANAGER_H

#include <string>
#include <vector> 

class OwnableProperty;
class Player;
class GameController;

// Runs an auction when a player doesn't buy a property, or when a bankrupt 
// player's properties go back to the bank
class AuctionManager{
        int currentHighBid;
        Player *currentWinner; // nullptr until someone bids

        //asks 1 bidder to raise or withdraw
        //returns their new total bid or -1 if they chose to withdraw from auction
        int promptBidder(Player &bidder, int minBid, const std::string &propertyName, GameController &game);

        //turns a number into text (e.g. 150 -> "150") so it can go in a prompt
        std::string numberToText(int n) const;
    public:
        // ctor
        AuctionManager();
        
        //goes around the players untill only one is left.
        // theypay their bid and get the property
        // if everyone withdraws without bidding, the property stays with the bank
        void startAuction(OwnableProperty &property, const std::vector<Player*> &activePlayers, GameController &game);

};

#endif