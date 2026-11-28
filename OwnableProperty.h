#ifndef OWNABLEPROPERTY_H
#define OWNABLEPROPERTY_H

#include <string>
#include "Square.h"
#include "MonopolyBlock.h"

class Player;
class GameController;
class Board;

// Abstract: every property works out its tuition diferently, 
// so calculateTuition() is pure virtual

class OwnableProperty : public Square{
    protected:
        int purchaseCost;
        bool mortgaged;
        MonopolyBlock block;
        Player *owner; // nullptr means the bank owns it. Non-owning pointer.
    public:
        OwnableProperty(const std::string &name, int index, int purchaseCost, MonopolyBlock block);

        // Unowned: offer it to the player. 
        // Owned: charge tuition
        void landOn(Player &p, GameController &game) override;

        // Each subclass (CampusBuilding, Residence, AthelticFacility) writes its own version
        virtual int calculateTuition(int diceRoll, const Board &board) const = 0;

        //owner gets half the purchase cost. false if unowned, already mortgaged, or has improvements
        bool mortgage();

        //owner pays half of the cost, plus 10% more unless paidImmediateFee is true
        bool unmortgage(bool paidImmediateFee);

        // a mortgaged property cost sthe new owner 10% right away: used for trades
        void transferOwnership(Player &newOwner, GameController &game);

        //getters
        int getPurchaseCost() const;
        bool isMortgaged() const;
        MonopolyBlock getBlock() const;
        Player *getOwner() const;
        // only CampusBuilding has improvements, so the default is 0
        virtual int getImprovementCount() const;
        //Printed price (+ imrpveoiment costs in CampusBuilding). Used for Tuition's 10% option
        virtual int getNetWorthContribution() const;

        //setters
        void setMortgaged(bool state);
        void setOwner(Player &newOwner);

        // virtual so CampusBuilding can also clear its improvements
        virtual void resetOwner();

        
};

#endif